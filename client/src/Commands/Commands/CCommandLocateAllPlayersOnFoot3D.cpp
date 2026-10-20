#include "stdafx.h"
#include "CCommandLocateAllPlayersOnFoot3D.h"
#include <CCoopMission.h>
#include <CMissionMode.h>
#include <CMissionLock.h>

// SWEET (the launcher at Sweet's house, one marker for all his missions) picks the mission by $flag_sweet_mission_counter, the
// global at byte offset 1808 of the compiled main.scm (SWEET_440: value 6 launches Cesar Vialpando, mission 19, individual
// only: docs/MISIONES_MODO.md). tools\check_main_layout.py keeps MAIN frozen, so the offset holds.
// the mission SWEET starts at his marker: 13 + the counter for the first seven (Tagging Up Turf .. Cesar Vialpando), -1 if
// it is another launcher or a later mission (then CMissionLock remembers it after the first blocked launch)
static int GetSweetMissionId(CRunningScript* script)
{
	if (strncmp(script->m_szName, "SWEET", 5) != 0)
		return -1;

	const int counter = *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[1808]);
	return (counter >= 0 && counter <= 6) ? 13 + counter : -1;
}

static bool IsIndividualOnlyStart(CRunningScript* script)
{
	return strncmp(script->m_szName, "SWEET", 5) == 0 && *reinterpret_cast<int*>(&CTheScripts::ScriptSpace[1808]) == 6;
}

void CCommandLocateAllPlayersOnFoot3D::Process(CRunningScript* script)
{
	script->CollectParameters(7);

	// alone: the player chose individual, or every other one did, or the mission is only played alone. Then the marker only
	// asks for him and any client can start it; in coop only the script authority (the host) runs it
	const bool bAlone = CMissionMode::IsPlayingAlone() || IsIndividualOnlyStart(script) || CCoopMission::IsLocalIndividualMission();

	if (!bAlone && !CCoopMission::IsScriptAuthority())
	{
		script->UpdateCompareFlag(false);
		return;
	}

	bool showMarker = ScriptParams[0] != 0;
	CVector* position = (CVector*)&ScriptParams[1];
	CVector* radius = (CVector*)&ScriptParams[4];
	
	bool result = Command<Commands::LOCATE_CHAR_ON_FOOT_3D>(
		CPools::GetPedRef(FindPlayerPed(0)), 
		position->x, position->y, position->z, 
		radius->x, radius->y, radius->z, 
		showMarker);

	if (result && !bAlone)
	{
		for (auto networkPlayer : CNetworkPlayerManager::m_pPlayers)
		{
			// the ones that play alone are not waited for
			if (networkPlayer->m_pPed && !networkPlayer->m_bIndividualMode && CCoopMission::ShouldIncludeNetworkPlayer(networkPlayer))
			{
				result = Command<Commands::LOCATE_CHAR_ON_FOOT_3D>(
					CPools::GetPedRef(networkPlayer->m_pPed), 
					position->x, position->y, position->z, 
					radius->x, radius->y, radius->z, 
					false);
			
				if (!result)
				{
					break;
				}
			}
		}
	}

	// somebody else plays the mission this marker would start (a story mission): it must not even start
	if (result && CMissionLock::IsLaunchBlocked(script, GetSweetMissionId(script)))
		result = false;

	script->UpdateCompareFlag(result);
}
