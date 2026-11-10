#pragma once
// The road route to the map waypoint of the player on the radar while driving (T57).
// Adapted from Karimov-Akbar/sa-coop (MIT), features/waypoint/Gps.cpp; see NOTICE.md.
class CGpsRoute {
public:
    static void Process();  // search scheduling, once a frame
    static void Draw();     // before the blips of the radar: the route lies under them
};
