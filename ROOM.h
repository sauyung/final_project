#ifndef ROOM_H
#define ROOM_H

#include <string>
using namespace std;

class ROOM
{
    public:
        // ROOM();
        ROOM(string name = "", string description = "");
        void SET(string name, string description);
        void SET_CONNECTED_ROOMS(ROOM* room_to_north, ROOM* room_to_east, ROOM* room_to_south, ROOM* room_to_west);
        void PRINT_ROOM();
        void PRINT_CONNECTIONS();
        ROOM* MOVE_TO_ROOM(string direction);

    private:
        string name;
        string description;
        ROOM* room_to_north;
        ROOM* room_to_east;
        ROOM* room_to_south;
        ROOM* room_to_west;
};

#endif