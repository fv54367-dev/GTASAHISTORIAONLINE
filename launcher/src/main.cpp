#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <windows.h>
#include <CommCtrl.h>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include "../resource.h"
#include "launcher.h"
#include "crc32.h"
#include "config.h"
#include "network/query.h"

#pragma comment(linker, \
    "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

// server list in the style of SA-MP/MTA: favourites + servers answering on the local networks (LAN, Radmin VPN...),
// "Conectar" downloads the server's story savegame and starts the game straight into it, see CLaunchManager (client)

enum
{
    ID_EDIT_NICK = 1001,
    ID_COMBO_START,
    ID_LIST,
    ID_EDIT_ADDRESS,
    ID_BTN_ADD,
    ID_BTN_REMOVE,
    ID_BTN_REFRESH,
    ID_BTN_CONNECT,
    ID_STATUS,
    ID_TIMER_POLL = 1,
    ID_TIMER_REFRESH = 2,
};

enum eStartMode
{
    START_STORY,
    START_NEW_GAME,
    START_SLOT_1,
    START_MENU = START_SLOT_1 + 8,
};

struct SServer
{
    std::string host;
    uint16_t port = Config::DEFAULT_PORT;
    sockaddr_in addr{};
    bool resolved = false;
    bool favourite = false;
    bool discovered = false;  // answered a broadcast, not added by the player

    bool responded = false;
    std::string name;
    std::string version;
    int players = 0;
    int maxPlayers = 0;
    uint32_t storySize = 0;
    uint32_t storyCrc = 0;
    uint32_t serverId = 0;
    DWORD sentAt = 0;
    int ping = -1;

    std::string Address() const { return host + ":" + std::to_string(port); }
};

static HWND g_hWnd, g_hNick, g_hStart, g_hList, g_hAddress, g_hStatus;
static HFONT g_hFont;
static SOCKET g_socket = INVALID_SOCKET;
static std::vector<SServer> g_servers;
static DWORD g_broadcastSentAt = 0;
static std::string g_gameDir;

static std::string IniPath()
{
    return g_gameDir + "\\CoopAndreas\\launcher.ini";
}

static void SetStatus(const std::string& text)
{
    SetWindowTextA(g_hStatus, text.c_str());
    UpdateWindow(g_hStatus);
}

static void PumpMessages()
{
    MSG msg;
    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
}

static bool Resolve(SServer& server)
{
    addrinfo hints{};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    addrinfo* result = nullptr;
    if (getaddrinfo(server.host.c_str(), nullptr, &hints, &result) != 0 || !result)
        return false;

    server.addr = *(sockaddr_in*)result->ai_addr;
    server.addr.sin_port = htons(server.port);
    server.resolved = true;
    freeaddrinfo(result);
    return true;
}

static bool ParseAddress(const std::string& text, std::string& host, uint16_t& port)
{
    std::string trimmed = text;
    trimmed.erase(std::remove_if(trimmed.begin(), trimmed.end(), [](char c) { return c == ' ' || c == '\t'; }),
        trimmed.end());
    if (trimmed.empty())
        return false;

    port = Config::DEFAULT_PORT;
    size_t colon = trimmed.find(':');
    if (colon != std::string::npos)
    {
        int value = atoi(trimmed.c_str() + colon + 1);
        if (value <= 0 || value > 65535)
            return false;
        port = (uint16_t)value;
        trimmed.resize(colon);
    }
    host = trimmed;
    return !host.empty();
}

static SServer* FindServer(const sockaddr_in& addr)
{
    for (auto& server : g_servers)
    {
        if (server.resolved && server.addr.sin_addr.s_addr == addr.sin_addr.s_addr &&
            server.addr.sin_port == addr.sin_port)
            return &server;
    }
    return nullptr;
}

// ---------------------------------------------------------------- settings

static void LoadSettings()
{
    std::string ini = IniPath();
    char buffer[256];

    GetPrivateProfileStringA("launcher", "nick", "", buffer, sizeof(buffer), ini.c_str());
    SetWindowTextA(g_hNick, buffer);

    int start = GetPrivateProfileIntA("launcher", "start", START_STORY, ini.c_str());
    SendMessageA(g_hStart, CB_SETCURSEL, std::clamp(start, 0, (int)START_MENU), 0);

    int count = GetPrivateProfileIntA("favourites", "count", 0, ini.c_str());
    for (int i = 0; i < count; i++)
    {
        GetPrivateProfileStringA("favourites", std::to_string(i).c_str(), "", buffer, sizeof(buffer), ini.c_str());
        SServer server;
        if (!ParseAddress(buffer, server.host, server.port))
            continue;
        server.favourite = true;
        Resolve(server);
        g_servers.push_back(server);
    }
}

static void SaveSettings()
{
    std::string ini = IniPath();
    CreateDirectoryA((g_gameDir + "\\CoopAndreas").c_str(), NULL);

    char buffer[256];
    GetWindowTextA(g_hNick, buffer, sizeof(buffer));
    WritePrivateProfileStringA("launcher", "nick", buffer, ini.c_str());

    int start = (int)SendMessageA(g_hStart, CB_GETCURSEL, 0, 0);
    WritePrivateProfileStringA("launcher", "start", std::to_string(start).c_str(), ini.c_str());

    WritePrivateProfileStringA("favourites", NULL, NULL, ini.c_str());
    int count = 0;
    for (auto& server : g_servers)
    {
        if (!server.favourite)
            continue;
        WritePrivateProfileStringA("favourites", std::to_string(count++).c_str(), server.Address().c_str(), ini.c_str());
    }
    WritePrivateProfileStringA("favourites", "count", std::to_string(count).c_str(), ini.c_str());
}

// ---------------------------------------------------------------- list view

static void UpdateList()
{
    int selected = ListView_GetNextItem(g_hList, -1, LVNI_SELECTED);
    std::string selectedAddress;
    if (selected >= 0 && selected < (int)g_servers.size())
        selectedAddress = g_servers[selected].Address();

    // favourites first, then the ones found on the network
    std::stable_sort(g_servers.begin(), g_servers.end(),
        [](const SServer& a, const SServer& b) { return a.favourite > b.favourite; });

    SendMessageA(g_hList, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(g_hList);
    for (int i = 0; i < (int)g_servers.size(); i++)
    {
        const SServer& server = g_servers[i];
        std::string name = server.responded ? server.name : (server.resolved ? "(sin respuesta)" : "(direccion invalida)");
        if (server.favourite)
            name = "* " + name;
        std::string address = server.Address();
        std::string players = server.responded ? std::to_string(server.players) + "/" + std::to_string(server.maxPlayers) : "-";
        std::string ping = server.responded && server.ping >= 0 ? std::to_string(server.ping) : "-";
        std::string story = !server.responded ? "-" : (server.storySize ? "Si" : "No");
        std::string version = server.responded ? server.version : "-";

        LVITEMA item{};
        item.mask = LVIF_TEXT;
        item.iItem = i;
        item.pszText = (LPSTR)name.c_str();
        ListView_InsertItem(g_hList, &item);
        ListView_SetItemText(g_hList, i, 1, (LPSTR)address.c_str());
        ListView_SetItemText(g_hList, i, 2, (LPSTR)players.c_str());
        ListView_SetItemText(g_hList, i, 3, (LPSTR)ping.c_str());
        ListView_SetItemText(g_hList, i, 4, (LPSTR)story.c_str());
        ListView_SetItemText(g_hList, i, 5, (LPSTR)version.c_str());

        if (address == selectedAddress)
            ListView_SetItemState(g_hList, i, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    }
    SendMessageA(g_hList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(g_hList, NULL, TRUE);
}

static SServer* FindServer(const std::string& address)
{
    for (auto& server : g_servers)
    {
        if (server.Address() == address)
            return &server;
    }
    return nullptr;
}

static SServer* GetSelectedServer()
{
    int selected = ListView_GetNextItem(g_hList, -1, LVNI_SELECTED);
    if (selected < 0 || selected >= (int)g_servers.size())
        return nullptr;
    return &g_servers[selected];
}

// ---------------------------------------------------------------- queries

static void SendQuery(const sockaddr_in& addr, uint8_t type, const void* payload = nullptr, int payloadSize = 0,
    SOCKET sock = g_socket)
{
    uint8_t buffer[64];
    memcpy(buffer, ServerQuery::HEADER, sizeof(ServerQuery::HEADER));
    buffer[sizeof(ServerQuery::HEADER)] = type;
    if (payloadSize)
        memcpy(buffer + ServerQuery::HEADER_SIZE, payload, payloadSize);
    sendto(sock, (const char*)buffer, ServerQuery::HEADER_SIZE + payloadSize, 0, (const sockaddr*)&addr, sizeof(addr));
}

static std::vector<uint32_t> GetBroadcastAddresses()
{
    std::vector<uint32_t> result = {INADDR_BROADCAST};

    ULONG size = 0;
    GetIpAddrTable(nullptr, &size, FALSE);
    std::vector<uint8_t> buffer(size);
    auto* table = (MIB_IPADDRTABLE*)buffer.data();
    if (size == 0 || GetIpAddrTable(table, &size, FALSE) != NO_ERROR)
        return result;

    for (DWORD i = 0; i < table->dwNumEntries; i++)
    {
        uint32_t addr = ntohl(table->table[i].dwAddr);
        uint32_t mask = ntohl(table->table[i].dwMask);
        if (addr == 0 || (addr >> 24) == 127 || mask == 0)
            continue;
        result.push_back((addr & mask) | ~mask);
    }
    return result;
}

static void RefreshAll()
{
    DWORD now = GetTickCount();
    for (auto& server : g_servers)
    {
        if (!server.resolved)
            Resolve(server);
        if (!server.resolved)
            continue;
        server.sentAt = now;
        SendQuery(server.addr, ServerQuery::INFO_REQUEST);
    }

    g_broadcastSentAt = now;
    for (uint32_t broadcast : GetBroadcastAddresses())
    {
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = htonl(broadcast);
        addr.sin_port = htons(Config::DEFAULT_PORT);
        SendQuery(addr, ServerQuery::INFO_REQUEST);
    }
}

template <typename T>
static bool Read(const uint8_t*& p, const uint8_t* end, T& value)
{
    if (end - p < (int)sizeof(T))
        return false;
    memcpy(&value, p, sizeof(T));
    p += sizeof(T);
    return true;
}

static bool ReadString(const uint8_t*& p, const uint8_t* end, std::string& value)
{
    uint8_t length;
    if (!Read(p, end, length) || end - p < length)
        return false;
    value.assign((const char*)p, length);
    p += length;
    return true;
}

static void PollReplies()
{
    bool changed = false;
    uint8_t buffer[2048];
    sockaddr_in from{};
    int fromLength = sizeof(from);

    int received;
    while ((received = recvfrom(g_socket, (char*)buffer, sizeof(buffer), 0, (sockaddr*)&from, &fromLength)) > 0)
    {
        fromLength = sizeof(from);
        if (received < ServerQuery::HEADER_SIZE || memcmp(buffer, ServerQuery::HEADER, sizeof(ServerQuery::HEADER)) != 0 ||
            buffer[sizeof(ServerQuery::HEADER)] != ServerQuery::INFO_REPLY)
            continue;

        const uint8_t* p = buffer + ServerQuery::HEADER_SIZE;
        const uint8_t* end = buffer + received;
        uint16_t players, maxPlayers;
        uint32_t storySize, storyCrc;
        std::string name, version;
        uint32_t serverId = 0;
        if (!Read(p, end, players) || !Read(p, end, maxPlayers) || !Read(p, end, storySize) ||
            !Read(p, end, storyCrc) || !ReadString(p, end, name) || !ReadString(p, end, version))
            continue;
        Read(p, end, serverId);

        SServer* server = FindServer(from);
        if (!server)
        {
            SServer found;
            char ip[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &from.sin_addr, ip, sizeof(ip));
            found.host = ip;
            found.port = ntohs(from.sin_port);
            found.addr = from;
            found.resolved = true;
            found.discovered = true;
            found.sentAt = g_broadcastSentAt;
            g_servers.push_back(found);
            server = &g_servers.back();
        }

        server->responded = true;
        server->serverId = serverId;
        server->players = players;
        server->maxPlayers = maxPlayers;
        server->storySize = storySize;
        server->storyCrc = storyCrc;
        server->name = name;
        server->version = version;
        server->ping = (int)(GetTickCount() - (server->sentAt ? server->sentAt : g_broadcastSentAt));
        changed = true;
    }

    if (!changed)
        return;

    // the same server answers once per network it is on (LAN, VPN...): drop the discovered copies
    for (size_t i = 0; i < g_servers.size(); i++)
    {
        for (size_t j = 0; j < g_servers.size(); j++)
        {
            if (i == j || !g_servers[i].serverId || g_servers[i].serverId != g_servers[j].serverId || !g_servers[j].discovered)
                continue;
            if (!g_servers[i].discovered || i < j)
            {
                g_servers.erase(g_servers.begin() + j);
                i = (size_t)-1;
                break;
            }
        }
    }
    UpdateList();
}

// ---------------------------------------------------------------- story download

static bool ReadFileBytes(const std::string& path, std::vector<uint8_t>& data)
{
    std::ifstream file(path, std::ios::binary);
    if (!file)
        return false;
    data.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
    return true;
}

static bool DownloadStory(SServer& server, const std::string& path)
{
    std::vector<uint8_t> existing;
    if (ReadFileBytes(path, existing) && existing.size() == server.storySize &&
        Crc32(existing.data(), existing.size()) == server.storyCrc)
        return true;  // already have this one

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET)
        return false;

    uint32_t total = server.storySize;
    uint32_t crc = server.storyCrc;
    size_t chunkCount = (total + ServerQuery::STORY_CHUNK_SIZE - 1) / ServerQuery::STORY_CHUNK_SIZE;
    std::vector<uint8_t> data(total);
    std::vector<DWORD> requestedAt(chunkCount, 0);
    std::vector<bool> received(chunkCount, false);
    size_t receivedCount = 0;

    DWORD start = GetTickCount();
    DWORD lastProgress = 0;
    bool ok = false;

    while (GetTickCount() - start < 60000)
    {
        // keep up to 16 requests in flight, resend the ones without answer
        DWORD now = GetTickCount();
        int inFlight = 0;
        for (size_t i = 0; i < chunkCount && inFlight < 16; i++)
        {
            if (received[i])
                continue;
            if (requestedAt[i] == 0 || now - requestedAt[i] > 500)
            {
                uint32_t offset = (uint32_t)(i * ServerQuery::STORY_CHUNK_SIZE);
                SendQuery(server.addr, ServerQuery::STORY_REQUEST, &offset, sizeof(offset), sock);
                requestedAt[i] = now;
            }
            inFlight++;
        }

        fd_set set;
        FD_ZERO(&set);
        FD_SET(sock, &set);
        timeval timeout{0, 50 * 1000};
        while (select(0, &set, nullptr, nullptr, &timeout) > 0)
        {
            uint8_t buffer[2048];
            sockaddr_in from{};
            int fromLength = sizeof(from);
            int length = recvfrom(sock, (char*)buffer, sizeof(buffer), 0, (sockaddr*)&from, &fromLength);
            timeout = {0, 0};
            FD_ZERO(&set);
            FD_SET(sock, &set);

            if (length < ServerQuery::HEADER_SIZE || memcmp(buffer, ServerQuery::HEADER, sizeof(ServerQuery::HEADER)) != 0 ||
                buffer[sizeof(ServerQuery::HEADER)] != ServerQuery::STORY_REPLY)
                continue;

            const uint8_t* p = buffer + ServerQuery::HEADER_SIZE;
            const uint8_t* end = buffer + length;
            uint32_t offset, replyTotal, replyCrc;
            uint16_t chunkLength;
            if (!Read(p, end, offset) || !Read(p, end, replyTotal) || !Read(p, end, replyCrc) ||
                !Read(p, end, chunkLength) || end - p < chunkLength)
                continue;

            // the host saved again meanwhile, start over with the new one
            if (replyTotal != total || replyCrc != crc)
            {
                closesocket(sock);
                server.storySize = replyTotal;
                server.storyCrc = replyCrc;
                if (replyTotal == 0 || replyTotal > ServerQuery::MAX_STORY_SIZE)
                    return false;
                return DownloadStory(server, path);
            }

            size_t index = offset / ServerQuery::STORY_CHUNK_SIZE;
            if (offset % ServerQuery::STORY_CHUNK_SIZE != 0 || index >= chunkCount || received[index] ||
                offset + chunkLength > total)
                continue;

            memcpy(data.data() + offset, p, chunkLength);
            received[index] = true;
            receivedCount++;
        }

        if (GetTickCount() - lastProgress > 100)
        {
            lastProgress = GetTickCount();
            SetStatus("Descargando la historia del servidor... " + std::to_string(receivedCount * 100 / chunkCount) + "%");
            PumpMessages();
        }

        if (receivedCount == chunkCount)
        {
            ok = Crc32(data.data(), data.size()) == crc;
            break;
        }
    }
    closesocket(sock);

    if (!ok)
        return false;

    CreateDirectoryA((g_gameDir + "\\CoopAndreas").c_str(), NULL);
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    file.write((const char*)data.data(), data.size());
    return (bool)file;
}

// ---------------------------------------------------------------- connect

static std::string SanitizeNick(const std::string& nick)
{
    std::string result;
    for (char c : nick)
    {
        bool valid = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '[' ||
                     c == ']';
        result += valid ? c : '_';
    }
    if (result.size() > Config::MAX_NICKNAME_LENGTH)
        result.resize(Config::MAX_NICKNAME_LENGTH);
    return result;
}

static void Connect()
{
    char buffer[256];
    GetWindowTextA(g_hNick, buffer, sizeof(buffer));
    std::string nick = SanitizeNick(buffer);
    if (nick.empty())
    {
        MessageBoxA(g_hWnd, "Escribi tu nick primero.", "CoopAndreas", MB_ICONWARNING);
        return;
    }
    SetWindowTextA(g_hNick, nick.c_str());

    // g_servers changes while the replies are processed, keep the address and look it up again
    std::string address;
    if (SServer* selected = GetSelectedServer())
    {
        address = selected->Address();
    }
    else
    {
        SServer typed;
        GetWindowTextA(g_hAddress, buffer, sizeof(buffer));
        if (!ParseAddress(buffer, typed.host, typed.port) || !Resolve(typed))
        {
            MessageBoxA(g_hWnd, "Elegi un servidor de la lista o escribi su IP:puerto.", "CoopAndreas", MB_ICONWARNING);
            return;
        }
        address = typed.Address();
        if (!FindServer(address))
            g_servers.push_back(typed);
    }
    SServer* server = FindServer(address);

    int start = (int)SendMessageA(g_hStart, CB_GETCURSEL, 0, 0);
    std::string autoload;

    if (start == START_STORY)
    {
        if (!server->responded)
        {
            // ask once more, the reply tells whether there is a story
            server->sentAt = GetTickCount();
            SendQuery(server->addr, ServerQuery::INFO_REQUEST);
            DWORD waitStart = GetTickCount();
            while (server && !server->responded && GetTickCount() - waitStart < 1500)
            {
                Sleep(50);
                PollReplies();
                server = FindServer(address);
            }
        }

        SServer target = server ? *server : SServer();
        if (target.responded && target.storySize)
        {
            if (DownloadStory(target, g_gameDir + "\\CoopAndreas\\coopstory.b"))
                autoload = "story";
            else if (MessageBoxA(g_hWnd, "No se pudo descargar la historia del servidor.\n\nEntrar igual y elegir la partida en el menu del juego?",
                         "CoopAndreas", MB_ICONWARNING | MB_YESNO) != IDYES)
            {
                SetStatus("");
                return;
            }
        }
        else
        {
            int answer = MessageBoxA(g_hWnd,
                "El servidor todavia no tiene historia guardada (se guarda cuando el host guarda la partida en una casa).\n\n"
                "Si: empezar una partida nueva.\nNo: elegir la partida en el menu del juego.",
                "CoopAndreas", MB_ICONQUESTION | MB_YESNOCANCEL);
            if (answer == IDCANCEL)
                return;
            if (answer == IDYES)
                autoload = "new";
        }
    }
    else if (start == START_NEW_GAME)
    {
        autoload = "new";
    }
    else if (start >= START_SLOT_1 && start < START_SLOT_1 + 8)
    {
        autoload = "slot" + std::to_string(start - START_SLOT_1 + 1);
    }

    SaveSettings();

    std::string cmd = "\"gta_sa.exe\" -connect " + address + " -nick " + nick;
    if (!autoload.empty())
        cmd += " -autoload " + autoload;

    SetStatus("Abriendo el juego...");
    if (Launcher::LaunchProcess(cmd))
    {
        DestroyWindow(g_hWnd);
    }
    else
    {
        SetStatus("");
    }
}

static void AddFavourite()
{
    char buffer[256];
    GetWindowTextA(g_hAddress, buffer, sizeof(buffer));

    SServer server;
    if (!ParseAddress(buffer, server.host, server.port))
    {
        // no text: the selected server from the network becomes a favourite
        if (SServer* selected = GetSelectedServer())
        {
            selected->favourite = true;
            selected->discovered = false;
            SaveSettings();
            UpdateList();
        }
        return;
    }

    for (auto& existing : g_servers)
    {
        if (existing.host == server.host && existing.port == server.port)
        {
            existing.favourite = true;
            existing.discovered = false;
            SaveSettings();
            UpdateList();
            return;
        }
    }

    server.favourite = true;
    if (!Resolve(server))
        SetStatus("No se encontro " + server.host);
    g_servers.push_back(server);
    SetWindowTextA(g_hAddress, "");
    SaveSettings();
    UpdateList();
    RefreshAll();
}

static void RemoveSelected()
{
    int selected = ListView_GetNextItem(g_hList, -1, LVNI_SELECTED);
    if (selected < 0 || selected >= (int)g_servers.size())
        return;
    g_servers.erase(g_servers.begin() + selected);
    SaveSettings();
    UpdateList();
}

// ---------------------------------------------------------------- window

static HWND CreateChild(const char* className, const char* text, DWORD style, int x, int y, int w, int h, int id,
    DWORD exStyle = 0)
{
    HWND hChild = CreateWindowExA(exStyle, className, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h, g_hWnd,
        (HMENU)(INT_PTR)id, GetModuleHandleA(NULL), NULL);
    SendMessageA(hChild, WM_SETFONT, (WPARAM)g_hFont, TRUE);
    return hChild;
}

static void CreateControls()
{
    CreateChild("STATIC", "Nick:", 0, 12, 14, 40, 20, 0);
    g_hNick = CreateChild("EDIT", "", WS_TABSTOP | ES_AUTOHSCROLL, 56, 10, 190, 24, ID_EDIT_NICK, WS_EX_CLIENTEDGE);
    SendMessageA(g_hNick, EM_LIMITTEXT, Config::MAX_NICKNAME_LENGTH, 0);

    CreateChild("STATIC", "Al entrar:", 0, 270, 14, 70, 20, 0);
    g_hStart = CreateChild("COMBOBOX", "", WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL, 344, 10, 294, 300, ID_COMBO_START);
    SendMessageA(g_hStart, CB_ADDSTRING, 0, (LPARAM) "Cargar la historia del servidor");
    SendMessageA(g_hStart, CB_ADDSTRING, 0, (LPARAM) "Partida nueva");
    for (int i = 1; i <= 8; i++)
    {
        std::string text = "Mi partida guardada " + std::to_string(i);
        SendMessageA(g_hStart, CB_ADDSTRING, 0, (LPARAM)text.c_str());
    }
    SendMessageA(g_hStart, CB_ADDSTRING, 0, (LPARAM) "Elegir en el menu del juego");
    SendMessageA(g_hStart, CB_SETCURSEL, START_STORY, 0);

    g_hList = CreateChild(WC_LISTVIEWA, "", WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS, 12, 44, 626, 290,
        ID_LIST, WS_EX_CLIENTEDGE);
    ListView_SetExtendedListViewStyle(g_hList, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    const struct
    {
        const char* name;
        int width;
    } columns[] = {{"Servidor", 230}, {"Direccion", 140}, {"Jugadores", 70}, {"Ping", 50}, {"Historia", 60}, {"Version", 72}};
    for (int i = 0; i < (int)(sizeof(columns) / sizeof(columns[0])); i++)
    {
        LVCOLUMNA column{};
        column.mask = LVCF_TEXT | LVCF_WIDTH;
        column.pszText = (LPSTR)columns[i].name;
        column.cx = columns[i].width;
        ListView_InsertColumn(g_hList, i, &column);
    }

    CreateChild("STATIC", "IP:puerto", 0, 12, 348, 60, 20, 0);
    g_hAddress = CreateChild("EDIT", "", WS_TABSTOP | ES_AUTOHSCROLL, 76, 344, 180, 24, ID_EDIT_ADDRESS, WS_EX_CLIENTEDGE);
    CreateChild("BUTTON", "Agregar a favoritos", WS_TABSTOP, 264, 344, 140, 24, ID_BTN_ADD);
    CreateChild("BUTTON", "Quitar", WS_TABSTOP, 412, 344, 80, 24, ID_BTN_REMOVE);
    CreateChild("BUTTON", "Actualizar", WS_TABSTOP, 500, 344, 138, 24, ID_BTN_REFRESH);

    g_hStatus = CreateChild("STATIC", "", 0, 12, 392, 480, 20, ID_STATUS);
    CreateChild("BUTTON", "Conectar", WS_TABSTOP | BS_DEFPUSHBUTTON, 500, 382, 138, 36, ID_BTN_CONNECT);

    CreateChild("STATIC",
        "Basado en CoopAndreas de Tornamic (GPL-3.0) - github.com/Tornamic/CoopAndreas. Los servidores de la red local "
        "y Radmin VPN aparecen solos.",
        0, 12, 430, 626, 34, 0);
}

static LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_CREATE:
        {
            g_hWnd = hWnd;
            CreateControls();
            LoadSettings();
            UpdateList();
            RefreshAll();
            SetTimer(hWnd, ID_TIMER_POLL, 15, NULL);
            SetTimer(hWnd, ID_TIMER_REFRESH, 5000, NULL);
            return 0;
        }
        case WM_TIMER:
        {
            if (wParam == ID_TIMER_POLL)
                PollReplies();
            else if (wParam == ID_TIMER_REFRESH)
                RefreshAll();
            return 0;
        }
        case WM_COMMAND:
        {
            switch (LOWORD(wParam))
            {
                case ID_BTN_CONNECT:
                    Connect();
                    break;
                case ID_BTN_ADD:
                    AddFavourite();
                    break;
                case ID_BTN_REMOVE:
                    RemoveSelected();
                    break;
                case ID_BTN_REFRESH:
                    RefreshAll();
                    break;
            }
            return 0;
        }
        case WM_NOTIFY:
        {
            NMHDR* header = (NMHDR*)lParam;
            if (header->idFrom == ID_LIST && header->code == NM_DBLCLK)
                Connect();
            return 0;
        }
        case WM_CTLCOLORSTATIC:
        {
            SetBkMode((HDC)wParam, TRANSPARENT);
            return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
        }
        case WM_CLOSE:
            SaveSettings();
            DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hWnd, message, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow)
{
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    if (char* lastSlash = strrchr(path, '\\'))
        *lastSlash = '\0';
    g_gameDir = path;
    SetCurrentDirectoryA(g_gameDir.c_str());

    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);

    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    g_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    BOOL broadcast = TRUE;
    setsockopt(g_socket, SOL_SOCKET, SO_BROADCAST, (const char*)&broadcast, sizeof(broadcast));
    u_long nonBlocking = 1;
    ioctlsocket(g_socket, FIONBIO, &nonBlocking);

    NONCLIENTMETRICSA metrics{sizeof(metrics)};
    SystemParametersInfoA(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0);
    g_hFont = CreateFontIndirectA(&metrics.lfMessageFont);

    WNDCLASSEXA wc{sizeof(wc)};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    wc.lpszClassName = "CoopAndreasLauncher";
    wc.hIcon = (HICON)LoadImageA(hInstance, MAKEINTRESOURCEA(IDI_ICON1), IMAGE_ICON, GetSystemMetrics(SM_CXICON),
        GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR);
    wc.hIconSm = (HICON)LoadImageA(hInstance, MAKEINTRESOURCEA(IDI_ICON1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON),
        GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);
    RegisterClassExA(&wc);

    RECT rect = {0, 0, 650, 470};
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&rect, style, FALSE);
    HWND hWnd = CreateWindowExA(0, wc.lpszClassName, "CoopAndreas - Servidores", style, CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left, rect.bottom - rect.top, NULL, NULL, hInstance, NULL);
    ShowWindow(hWnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0)
    {
        if (!IsDialogMessageA(hWnd, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }

    closesocket(g_socket);
    WSACleanup();
    return 0;
}
