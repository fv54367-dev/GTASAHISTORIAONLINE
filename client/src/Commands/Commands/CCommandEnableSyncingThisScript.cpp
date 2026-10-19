#include "stdafx.h"
#include "CCommandEnableSyncingThisScript.h"
#include "COpCodeSync.h"

namespace
{
// `wait 0`: the custom command dispatcher always continues with the next command, so after terminating
// the script we make it decode this harmless command to leave the processing loop in the same frame
unsigned char g_wait0Command[] = {0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00};

// terminates the script like the vanilla `terminate_this_script` opcode, but from a custom command
void TerminateGuestMission(CRunningScript* pScript)
{
    if (pScript->m_bIsMission)
        CTheScripts::bAlreadyRunningAMissionScript = false;

    if (CTheScripts::OnAMissionFlag != 0)
        *(int32_t*)&CTheScripts::ScriptSpace[CTheScripts::OnAMissionFlag] = 0;

    CTheScripts::MissionCleanUp.Process();

    pScript->RemoveScriptFromList(&CTheScripts::pActiveScripts);
    pScript->AddScriptToList(&CTheScripts::pIdleScripts);
    pScript->m_bIsActive = false;

    pScript->m_pCurrentIP = g_wait0Command;
}
}  // namespace

void CCommandEnableSyncingThisScript::Process(CRunningScript* pScript)
{
    // a guest stepping on a story marker runs its own copy of the mission: only the host may start it.
    // the individual missions launched by LAUNCH_MISSION_LOCAL (SWEET6, Cesar) never call this command.
    if (CNetwork::m_bAuthenticated && !CLocalPlayer::m_bIsHost)
    {
        TerminateGuestMission(pScript);
        CChat::AddMessage("{c7a6ff}[Coop]{d6dce8} Solo el host puede iniciar las misiones de historia.");
        return;
    }

    assert(COpCodeSync::ms_iFreeSyncedScript < ARRAY_SIZE(COpCodeSync::ms_aszSyncedScripts));

    // CChat::AddMessage("CCommandEnableSyncingThisScript \"%s\"", pScript->m_szName);

    for (size_t i = 0; i < COpCodeSync::ms_iFreeSyncedScript; i++)
    {
        if (strnicmp(COpCodeSync::ms_aszSyncedScripts[i], pScript->m_szName, 7) == 0) 
        {
            return;
        }
    }

    strncpy_s(COpCodeSync::ms_aszSyncedScripts[COpCodeSync::ms_iFreeSyncedScript], 8, pScript->m_szName, 7);
    ++COpCodeSync::ms_iFreeSyncedScript;
}
