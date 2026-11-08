#include "stdafx.h"
#include "CCheatMenu.h"
#include "imgui.h"
#include "Debug/CImGui.h"
#include <CCheat.h>

enum eCheatAction
{
    CHEAT_NONE,
    CHEAT_HESOYAM,
    CHEAT_WEAPONS1,
    CHEAT_WEAPONS2,
    CHEAT_WEAPONS3,
    CHEAT_WEAPON_SKILLS,
    CHEAT_VEHICLE_SKILLS,
    CHEAT_STAMINA,
    CHEAT_MUSCLE,
    CHEAT_FAT,
    CHEAT_SKINNY,
    CHEAT_JETPACK,
    CHEAT_PARACHUTE,
    CHEAT_CLEAR_WANTED,
    CHEAT_NEVER_WANTED,
    CHEAT_REPAIR_VEHICLE,
    CHEAT_TANK,
    CHEAT_HUNTER,
    CHEAT_MONSTER,
    CHEAT_QUAD,
    CHEAT_STUNTPLANE,
    CHEAT_HOTRING,
    CHEAT_DOZER,
    CHEAT_VORTEX,
    CHEAT_CADDY,
    CHEAT_HEARSE,
    CHEAT_TRASHMASTER,
    CHEAT_SUNNY,
    CHEAT_EXTRA_SUNNY,
    CHEAT_CLOUDY,
    CHEAT_RAINY,
    CHEAT_FOGGY,
    CHEAT_STORM,
    CHEAT_SANDSTORM,
};

static eCheatAction ms_ePendingAction = CHEAT_NONE;
static bool ms_bInfiniteHealth = false;
static bool ms_bInfiniteAmmo = false;
static bool ms_bWasKeyDown = false;

static void SpawnCheatVehicle(int model)
{
    // VehicleCheat rejects interiors, failed streaming and a crowded vehicle pool.
    if (!CCheat::VehicleCheat(model))
        CChat::AddMessage("{c7a6ff}[Trucos]{d6dce8} No se pudo crear el vehiculo (interior, modelos o demasiados autos).");
}

static void RunCheat(eCheatAction action)
{
    CPlayerPed* player = FindPlayerPed(0);
    if (!player)
    {
        CChat::AddMessage("{c7a6ff}[Trucos]{d6dce8} No se pudo aplicar: el jugador no esta disponible.");
        return;
    }

    switch (action)
    {
        case CHEAT_HESOYAM: CCheat::MoneyArmourHealthCheat(); break;
        case CHEAT_WEAPONS1: CCheat::WeaponCheat1(); break;
        case CHEAT_WEAPONS2: CCheat::WeaponCheat2(); break;
        case CHEAT_WEAPONS3: CCheat::WeaponCheat3(); break;
        case CHEAT_WEAPON_SKILLS: CCheat::WeaponSkillsCheat(); break;
        case CHEAT_VEHICLE_SKILLS: CCheat::VehicleSkillsCheat(); break;
        case CHEAT_STAMINA: CCheat::StaminaCheat(); break;
        case CHEAT_MUSCLE: CCheat::MuscleCheat(); break;
        case CHEAT_FAT: CCheat::FatCheat(); break;
        case CHEAT_SKINNY: CCheat::SkinnyCheat(); break;
        case CHEAT_JETPACK: CCheat::JetpackCheat(); break;
        case CHEAT_PARACHUTE: CCheat::ParachuteCheat(); break;
        case CHEAT_CLEAR_WANTED: CCheat::WantedLevelDownCheat(); break;
        case CHEAT_NEVER_WANTED: CCheat::NotWantedCheat(); break;
        case CHEAT_REPAIR_VEHICLE:
            if (player->m_nPedFlags.bInVehicle && player->m_pVehicle)
            {
                player->m_pVehicle->Fix();
                player->m_pVehicle->m_fHealth = 1000.0f;
            }
            else
                CChat::AddMessage("{c7a6ff}[Trucos]{d6dce8} Subite a un vehiculo para repararlo.");
            break;
        case CHEAT_TANK: SpawnCheatVehicle(432); break;
        case CHEAT_HUNTER: SpawnCheatVehicle(425); break;
        case CHEAT_MONSTER: SpawnCheatVehicle(556); break;
        case CHEAT_QUAD: SpawnCheatVehicle(471); break;
        case CHEAT_STUNTPLANE: SpawnCheatVehicle(513); break;
        case CHEAT_HOTRING: SpawnCheatVehicle(494); break;
        case CHEAT_DOZER: SpawnCheatVehicle(486); break;
        case CHEAT_VORTEX: SpawnCheatVehicle(539); break;
        case CHEAT_CADDY: SpawnCheatVehicle(457); break;
        case CHEAT_HEARSE: SpawnCheatVehicle(442); break;
        case CHEAT_TRASHMASTER: SpawnCheatVehicle(408); break;
        case CHEAT_SUNNY: CCheat::SunnyWeatherCheat(); break;
        case CHEAT_EXTRA_SUNNY: CCheat::ExtraSunnyWeatherCheat(); break;
        case CHEAT_CLOUDY: CCheat::CloudyWeatherCheat(); break;
        case CHEAT_RAINY: CCheat::RainyWeatherCheat(); break;
        case CHEAT_FOGGY: CCheat::FoggyWeatherCheat(); break;
        case CHEAT_STORM: CCheat::StormCheat(); break;
        case CHEAT_SANDSTORM: CCheat::SandstormCheat(); break;
        default: break;
    }

    if ((action == CHEAT_MUSCLE || action == CHEAT_FAT || action == CHEAT_SKINNY) &&
        player->m_ePedState == PEDSTATE_DRIVING)
        CChat::AddMessage("{c7a6ff}[Trucos]{d6dce8} Estadisticas aplicadas; baja del vehiculo y repeti para actualizar el aspecto.");
}

static void ProcessToggles()
{
    CPlayerPed* player = FindPlayerPed(0);
    if (!player)
        return;

    if (ms_bInfiniteHealth && player->m_fHealth > 0.0f && player->m_fHealth < player->m_fMaxHealth)
        player->m_fHealth = player->m_fMaxHealth;

    if (ms_bInfiniteAmmo)
    {
        CWeapon& weapon = player->m_aWeapons[player->m_nActiveWeaponSlot];
        if (weapon.m_eWeaponType >= WEAPON_GRENADE && weapon.m_eWeaponType <= WEAPON_CAMERA &&
            weapon.m_eWeaponType != WEAPON_DETONATOR && weapon.m_nTotalAmmo < 9000)
            weapon.m_nTotalAmmo = 9999;
    }
}

void CCheatMenu::SetOpen(bool open)
{
    ms_bOpen = open;

    if (open)
        CPad::GetPad(0)->DisablePlayerControls |= 0x400;
    else
    {
        CPad::GetPad(0)->DisablePlayerControls &= ~0x400;
        // CImGui sets 0x200 while the mouse hovers one of its windows and only clears it while it draws: after closing
        // the menu nothing draws any more, so the bit stayed set and the player could not move or turn the camera
        if (!CImGui::ms_bActive)
            CPad::GetPad(0)->DisablePlayerControls &= ~0x200;
    }

    static_cast<IDirect3DDevice9*>(RwD3D9GetCurrentD3DDevice())->ShowCursor(open || CImGui::ms_bActive);
    ImGui::GetIO().MouseDrawCursor = open || CImGui::ms_bActive;
}

void CCheatMenu::Init()
{
    Events::gameProcessEvent.after += []
    {
        bool keyDown = (GetAsyncKeyState(ms_nToggleKey) & 0x8000) != 0;
        bool canToggle = GetForegroundWindow() == RsGlobal.ps->window && !CChat::m_bInputActive &&
                         !FrontEndMenuManager.m_bMenuActive;

        if (keyDown && !ms_bWasKeyDown && canToggle)
            SetOpen(!ms_bOpen);
        ms_bWasKeyDown = keyDown;

        if (ms_bOpen && FrontEndMenuManager.m_bMenuActive)
            SetOpen(false);

        if (ms_ePendingAction != CHEAT_NONE)
        {
            RunCheat(ms_ePendingAction);
            ms_ePendingAction = CHEAT_NONE;
        }

        ProcessToggles();
    };
}

static void CheatButton(const char* label, eCheatAction action)
{
    if (ImGui::Button(label, ImVec2(180.0f, 0.0f)))
        ms_ePendingAction = action;
}

void CCheatMenu::Draw()
{
    ImGui::SetNextWindowPos(ImVec2(40.0f, 120.0f), ImGuiCond_FirstUseEver);
    ImGui::Begin("Trucos", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse);

    ImGui::TextUnformatted("Personaje: solo vos. Clima del host: todos. F8 cierra.");
    ImGui::Separator();

    if (ImGui::CollapsingHeader("Personaje", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Checkbox("Vida infinita", &ms_bInfiniteHealth);
        ImGui::SameLine();
        ImGui::Checkbox("Municion infinita", &ms_bInfiniteAmmo);
        CheatButton("Vida + chaleco + $250.000", CHEAT_HESOYAM);
        ImGui::SameLine();
        CheatButton("Quitar busqueda", CHEAT_CLEAR_WANTED);
        CheatButton("Nunca buscado (on/off)", CHEAT_NEVER_WANTED);
        ImGui::SameLine();
        CheatButton("Stamina maxima", CHEAT_STAMINA);
        CheatButton("Musculo maximo", CHEAT_MUSCLE);
        ImGui::SameLine();
        CheatButton("Gordo", CHEAT_FAT);
        CheatButton("Flaco", CHEAT_SKINNY);
        ImGui::SameLine();
        CheatButton("Jetpack", CHEAT_JETPACK);
        CheatButton("Paracaidas", CHEAT_PARACHUTE);
    }

    if (ImGui::CollapsingHeader("Armas y habilidades", ImGuiTreeNodeFlags_DefaultOpen))
    {
        CheatButton("Armas 1 (pandilla)", CHEAT_WEAPONS1);
        ImGui::SameLine();
        CheatButton("Armas 2 (profesional)", CHEAT_WEAPONS2);
        CheatButton("Armas 3 (pesadas)", CHEAT_WEAPONS3);
        ImGui::SameLine();
        CheatButton("Habilidad de armas", CHEAT_WEAPON_SKILLS);
        CheatButton("Habilidad de manejo", CHEAT_VEHICLE_SKILLS);
    }

    if (ImGui::CollapsingHeader("Vehiculos"))
    {
        CheatButton("Reparar mi vehiculo", CHEAT_REPAIR_VEHICLE);
        ImGui::SameLine();
        CheatButton("Tanque (Rhino)", CHEAT_TANK);
        CheatButton("Helicoptero Hunter", CHEAT_HUNTER);
        ImGui::SameLine();
        CheatButton("Monster truck", CHEAT_MONSTER);
        CheatButton("Cuatriciclo", CHEAT_QUAD);
        ImGui::SameLine();
        CheatButton("Avion de acrobacias", CHEAT_STUNTPLANE);
        CheatButton("Hotring", CHEAT_HOTRING);
        ImGui::SameLine();
        CheatButton("Topadora", CHEAT_DOZER);
        CheatButton("Vortex", CHEAT_VORTEX);
        ImGui::SameLine();
        CheatButton("Carrito de golf", CHEAT_CADDY);
        CheatButton("Coche funebre", CHEAT_HEARSE);
        ImGui::SameLine();
        CheatButton("Camion de basura", CHEAT_TRASHMASTER);
    }

    if (ImGui::CollapsingHeader("Clima"))
    {
        if (CLocalPlayer::m_bIsHost || !CNetwork::m_bAuthenticated)
        {
            CheatButton("Soleado", CHEAT_SUNNY);
            ImGui::SameLine();
            CheatButton("Muy soleado", CHEAT_EXTRA_SUNNY);
            CheatButton("Nublado", CHEAT_CLOUDY);
            ImGui::SameLine();
            CheatButton("Lluvia", CHEAT_RAINY);
            CheatButton("Niebla", CHEAT_FOGGY);
            ImGui::SameLine();
            CheatButton("Tormenta", CHEAT_STORM);
            CheatButton("Tormenta de arena", CHEAT_SANDSTORM);
        }
        else
        {
            ImGui::TextUnformatted("Solo el host puede cambiar el clima (se sincroniza a todos).");
        }
    }

    ImGui::End();
}
