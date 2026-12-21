#include <iostream>
using namespace std;

#include "ROOM.h"

// ROOM::ROOM()
// {
//     this->name = "";
//     this->description = "";

//     this->room_to_north = nullptr;
//     this->room_to_east = nullptr;
//     this->room_to_south = nullptr;
//     this->room_to_west = nullptr;
// }

ROOM::ROOM(string name, string description)
{
    this->name = name;
    this->description = description;

    this->room_to_north = nullptr;
    this->room_to_east = nullptr;
    this->room_to_south = nullptr;
    this->room_to_west = nullptr;
}

void ROOM::SET(string name, string description)
{
    this->name = name;
    this->description = description;

    this->room_to_north = nullptr;
    this->room_to_east = nullptr;
    this->room_to_south = nullptr;
    this->room_to_west = nullptr;
}

void ROOM::SET_CONNECTED_ROOMS(ROOM* room_to_north, ROOM* room_to_east, ROOM* room_to_south, ROOM* room_to_west)
{
    this->room_to_north = room_to_north;
    this->room_to_east = room_to_east;
    this->room_to_south = room_to_south;
    this->room_to_west = room_to_west;
}

void ROOM::PRINT_ROOM()
{
    cout << name << endl;
    cout << description << endl << endl;
}

void ROOM::PRINT_CONNECTIONS()
{
    cout << "From this room, you can head: ";
    if (room_to_north != nullptr)
    {
        cout << "north ";
    }
    if (room_to_east != nullptr)
    {
        cout << "east ";
    }
    if (room_to_south != nullptr)
    {
        cout << "south ";
    }
    if (room_to_west != nullptr)
    {
        cout << "west ";
    }
    cout << endl << endl;
}

ROOM* ROOM::MOVE_TO_ROOM(string direction)
{
    ROOM* next_room = nullptr;
    if (direction == "north")
    {
        next_room = room_to_north;
    }
    else if (direction == "east")
    {
        next_room = room_to_east;
    }
    else if (direction == "south")
    {
        next_room = room_to_south;
    }
    else if (direction == "west")
    {
        next_room = room_to_west;
    }
    else
    {
        cout << "Invalid command. Try again." << endl << endl;
        return this;
    }

    if (next_room == nullptr)
    {
        cout << "You can't go that way. Try again." << endl << endl;
        return this;
    }

    return next_room;
}