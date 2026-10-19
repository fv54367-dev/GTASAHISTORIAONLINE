#pragma once

// Stream in/out of remote ambient vehicles and peds: far away ones only keep their CNetworkVehicle/CNetworkPed record
// (last position, health, damage...) and get created again when the local player comes close. This keeps the game's
// vehicle/ped pools and the model streaming free of entities nobody near us can see.
// Never streamed out: entities synced by this client, mission entities and vehicles with a player inside.
class CStreamingSync
{
public:
    static constexpr float VEHICLE_STREAM_IN = 220.0f;
    static constexpr float VEHICLE_STREAM_OUT = 260.0f;
    static constexpr float AIRCRAFT_STREAM_IN = 450.0f;
    static constexpr float AIRCRAFT_STREAM_OUT = 500.0f;
    static constexpr float PED_STREAM_IN = 120.0f;
    static constexpr float PED_STREAM_OUT = 150.0f;

    // players closer than this share the ambient traffic/pedestrians: only the one with the lowest id generates them
    static constexpr float SHARED_GENERATION_RADIUS = 300.0f;

    // interior duplicates: a remote ped whose area is unknown is taken as inside our interior when it is this close
    // (interior coordinates are far away from the main map), and a scripted ped is a duplicate when our own copy of
    // the same model is this close
    static constexpr float INTERIOR_SAME_AREA_RADIUS = 60.0f;
    static constexpr float INTERIOR_DUPLICATE_PED_RADIUS = 2.5f;

    static void Process();

    // true if another player with a lower id is within SHARED_GENERATION_RADIUS, this client must not generate
    // new ambient vehicles/peds (he already fills the area and every client receives them)
    static bool IsOtherPlayerGeneratingNearby();

    // should a remote ambient entity spawned at this position be created right away?
    static bool ShouldCreateVehicleAt(int modelId, unsigned char createdBy, const CVector& pos);
    static bool ShouldCreatePedAt(unsigned char createdBy, const CVector& pos);

    // should a PED_SPAWN arriving from another player be created only as a suppressed record? (the sender is in the
    // same interior as us: we already have our own population/scripted peds there)
    static bool ShouldSuppressPedSpawn(unsigned char createdBy, const CVector& pos, int modelId,
        unsigned char creatorArea);

    // area of the interior the local player is in (0 = main map)
    static unsigned char GetLocalInteriorArea();
};
