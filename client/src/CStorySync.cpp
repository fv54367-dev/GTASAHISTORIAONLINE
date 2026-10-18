#include "stdafx.h"
#include "CStorySync.h"
#include <CGenericGameStorage.h>

static void UploadSavegame(const char* path)
{
    FILE* file = fopen(path, "rb");
    if (!file)
        return;

    std::vector<uint8_t> data;
    uint8_t buffer[4096];
    size_t read;
    while ((read = fread(buffer, 1, sizeof(buffer), file)) > 0)
    {
        data.insert(data.end(), buffer, buffer + read);
    }
    fclose(file);

    if (data.empty() || data.size() > 1024 * 1024)
        return;

    auto* pChunk = new Packets::Players::StorySaveChunk();
    for (size_t offset = 0; offset < data.size(); offset += Packets::Players::StorySaveChunk::MAX_CHUNK_SIZE)
    {
        pChunk->totalSize = (uint32_t)data.size();
        pChunk->offset = (uint32_t)offset;
        pChunk->length = (uint16_t)std::min<size_t>(Packets::Players::StorySaveChunk::MAX_CHUNK_SIZE, data.size() - offset);
        memcpy(pChunk->data, data.data() + offset, pChunk->length);
        GetPacketFactory().Send(*pChunk);
    }
    delete pChunk;

    CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Partida guardada en el servidor: es la historia que cargan todos al entrar.");
}

// C_PcSave::SaveSlot from the save menu, 0 = saved
static int __fastcall C_PcSave__SaveSlot_Hook(void* This, SKIP_EDX, int slot)
{
    int result = plugin::CallMethodAndReturn<int, 0x619060>(This, slot);

    if (result == 0 && CLocalPlayer::m_bIsHost && CNetwork::m_bAuthenticated)
    {
        UploadSavegame(CGenericGameStorage::ms_ValidSaveName);
    }

    return result;
}

void CStorySync::InjectHooks()
{
    patch::RedirectCall(0x578DFA, C_PcSave__SaveSlot_Hook);
}
