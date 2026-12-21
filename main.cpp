#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include "ROOM.h"
#include "RACCOON.h"
using namespace std;

int noof_moves = 0;
const int max_moves = 50;

void Print_Raccoon();
void Print_Bat();
void Print_Help();
void Print_Moves_Remaining();
void Print_Ending(int final_score);

int main()
{
    srand(time(0));

    string user_input;
    // int noof_moves = 0;
    // const int max_moves = 50;

    // setting up the game map
    int noof_rooms = 22;
    ROOM* location;
    location = new ROOM[noof_rooms];

    location[0].SET("FOREST", "Surrounding you is a vast landscape of trees, with a lone house that seems out of place ahead of you.");
    location[1].SET("FRONTYARD", "An area of freshly cut green grass with multiple paths.");
    location[2].SET("GARAGE", "Seems to be a normal garage. Upon closer inspection, on the door is a keyhole awaiting a key.");
    location[3].SET("CAR", "A well-maintained used family car. Maybe you can get inside somehow.");
    location[4].SET("BACKYARD", "A vast area of green behind the house as far as the eye can see.");
    location[5].SET("POOL", "A small mid-depth pool in the backyard. Next to it seems to be a seating area with a recently-used grill.");
    location[6].SET("FOYER", "A warm and welcoming home with a sweeping staircase next to the entrance.");
    location[7].SET("LIVING_ROOM", "The room for fun family activities. A warm fireplace sits in the corner.");
    location[8].SET("DINING_ROOM", "A round table surrounded by multiple chairs sits in the middle of the room.");
    location[9].SET("PANTRY", "Small room between the dining room and kitchen with a drink station");
    location[10].SET("KITCHEN", "The smell of recently cooked food lingers in the air.");
    location[11].SET("HALLWAY_1", "Short corridor that leads to several bedrooms");
    location[12].SET("HALLWAY_2", "A corridor that can lead you upstairs or downstairs.");
    location[13].SET("MASTER_BEDROOM", "A large room with an appropriately large bed. Next to it is a bedside drawer.");
    location[14].SET("BATHROOM", "Very spacious. The counter has various shiny items.");
    location[15].SET("BEDROOM_1", "Seems to be an athletic child's dream bedroom.");
    location[16].SET("SHELF", "Sports trophies are organized along this shelf. A baseball bat leans against the shelf.");
    location[17].SET("BEDROOM_2", "Seems to be an artistic child's dream bedroom.");
    location[18].SET("VANITY", "A locked jewelry box sits atop this paint-stained vanity. What could be inside?");
    location[19].SET("ATTIC", "Carpeted flooring makes for a cozy top floor.");
    location[20].SET("HANGOUT_AREA", "Area with multiple floor mattresses and a gaming console underneath the TV.");
    location[21].SET("OFFICE_AREA", "A gaming set up sits against the wall next to a shelf with textbooks.");

    location[0].SET_CONNECTED_ROOMS(&location[1], nullptr, nullptr, nullptr);
    location[1].SET_CONNECTED_ROOMS(&location[6], &location[5], &location[0], &location[2]);
    location[2].SET_CONNECTED_ROOMS(&location[3], &location[1], nullptr, nullptr);
    location[3].SET_CONNECTED_ROOMS(nullptr, nullptr, &location[2], nullptr);
    location[4].SET_CONNECTED_ROOMS(nullptr, &location[5], &location[10], nullptr);
    location[5].SET_CONNECTED_ROOMS(&location[4], &location[4], &location[1], nullptr);
    location[6].SET_CONNECTED_ROOMS(&location[7], &location[8], &location[1], &location[11]);
    location[7].SET_CONNECTED_ROOMS(nullptr, &location[8], &location[6], nullptr);
    location[8].SET_CONNECTED_ROOMS(&location[9], nullptr, &location[6], &location[7]);
    location[9].SET_CONNECTED_ROOMS(&location[10], &location[12], &location[8], nullptr);
    location[10].SET_CONNECTED_ROOMS(nullptr, nullptr, &location[9], &location[4]);
    location[11].SET_CONNECTED_ROOMS(&location[12], &location[13], &location[6], &location[15]);
    location[12].SET_CONNECTED_ROOMS(&location[19], &location[9], &location[11], &location[17]);
    location[13].SET_CONNECTED_ROOMS(&location[14], nullptr, nullptr, &location[11]);
    location[14].SET_CONNECTED_ROOMS(nullptr, nullptr, &location[13], nullptr);
    location[15].SET_CONNECTED_ROOMS(&location[16], &location[11], nullptr, nullptr);
    location[16].SET_CONNECTED_ROOMS(nullptr, nullptr, &location[15], nullptr);
    location[17].SET_CONNECTED_ROOMS(&location[18], &location[12], nullptr, nullptr);
    location[18].SET_CONNECTED_ROOMS(nullptr, nullptr, &location[17], nullptr);
    location[19].SET_CONNECTED_ROOMS(&location[12], &location[20], nullptr, &location[21]);
    location[20].SET_CONNECTED_ROOMS(&location[19], nullptr, &location[19], &location[19]);
    location[21].SET_CONNECTED_ROOMS(&location[19], &location[19], &location[19], nullptr);


    // "title screen"
    cout << "==============================" << endl;
    cout << "  Welcome to Raccoon Raider!" << endl;
    cout << "==============================" << endl << endl;

    cout << "Press Enter to continue" << endl;
    getline(cin, user_input);
    cout << endl << endl;


    // introduction
    Print_Raccoon();
    cout << "Scraps (Boss): Bandit, here is your first mission. The only house in the middle of" << endl;
    cout << "this forest is rumored to have valuables. I also heard that the residents" << endl;
    cout << "are leaving for vacation tonight. I want you to head over there at midnight" << endl;
    cout << "and grab some of the goods for me. Report back to the forest before dawn." << endl << endl;

    cout << "Press Enter to continue" << endl;
    getline(cin, user_input);
    cout << endl << endl;

    cout << "Tasks:" << endl;
    cout << "Gain points by progressing, eating, grabbing valuables." << endl;
    cout << "Most actions advance time. You are given 50 actions before it becomes dawn." << endl;
    cout << "(If you are confused, you can type \"help\" for tips from big boss Scraps.)" << endl;
    cout << "(If you want to know the time, you can type \"moves\" to check how long until dawn.)" << endl;
    cout << "(If you want to know your score, you can type \"score\" to check how the raid is going.)" << endl;
    cout << "(If you want Bandit to call it a night, type \"quit\" to advance time to dawn.)" << endl << endl;

    cout << "Press Enter to continue" << endl;
    getline(cin, user_input);
    cout << endl << endl;


    // starting room: forest
    cout << "==============================" << endl;
    cout << "Bandit starts the night at: " << endl << endl;
    ROOM* current_location = &location[0];
    ROOM* next_location = nullptr;
    RACCOON Bandit("Bandit");

    
    // gameplay loop runs as long as it is not dawn
    while(noof_moves < max_moves)
    {
        current_location->PRINT_ROOM();
        current_location->PRINT_CONNECTIONS();

        cout << "==============================" << endl;
        cout << "What should Bandit do? ";
        getline(cin, user_input);
        for (unsigned int i = 0; i < user_input.size(); i++)
        {
            user_input.at(i) = tolower(user_input.at(i));
        }
        cout << endl;

        if (user_input == "quit")
        {
            break;
        }
        else if (user_input == "help")
        {
            Print_Help();
        }
        else if (user_input == "moves")
        {
            Print_Moves_Remaining();
        }
        else if (user_input == "score")
        {
            Bandit.PRINT_SCORE();
        }
        else if (((current_location == &location[1]) && (user_input == "dig")) || ((current_location == &location[4]) && (user_input == "dig")))
        {
            int rng;
            rng = rand() % 100;
            if (rng >= 0 && rng < 60)
            {
                cout << "Bandit dug up some trash from the ground. Definitely not valuable to big boss Scraps." << endl;
                Bandit.UPDATE_SCORE(0);
            }
            else if (rng >= 60 && rng < 85)
            {
                cout << "Bandit dug up a small nut from the ground. Not valuable, but food is food." << endl;
                cout << "Bandit eats the small nut." << endl;
                Bandit.UPDATE_SCORE(1);
            }
            else if (rng >= 85 && rng < 95)
            {
                cout << "Bandit dug up some cash buried in the ground. Not bad." << endl;
                Bandit.UPDATE_SCORE(3);
            }
            else
            {
                cout << "Jackpot! Bandit dug up a valuable gemstone Definitely worth a lot." << endl;
                cout << "Big Boss Scraps will be happy about this one." << endl;
                Bandit.UPDATE_SCORE(5);
            }
            cout << endl;
            noof_moves = noof_moves + 2;
        }
        else if ((current_location == &location[2]) && (user_input == "north") && (Bandit.GET_KEY_STATUS() == false))
        {
            cout << "The garage door is locked. You need a key to enter." << endl << endl;
        }
        else if ((current_location == &location[3]) && (user_input == "bat") && (Bandit.GET_BAT_STATUS() == true) && (Bandit.GET_CAR_STATUS() == false))
        {
            cout << "Bandit swings the baseball bat, breaking the windshield of the car." << endl << endl;
            Bandit.UPDATE_CAR();
            Bandit.UPDATE_SCORE(2);
            noof_moves++;
        }
        else if ((current_location == &location[3]) && (user_input == "search") && (Bandit.GET_CAR_STATUS() == true) && (Bandit.GET_CASH_STATUS() == false))
        {
            cout << "Bandit checks the glove compartment and finds a roll of cash. Very nice." << endl << endl;
            Bandit.UPDATE_CASH();
            Bandit.UPDATE_SCORE(3);
            noof_moves++;
        }
        else if ((current_location == &location[7]) && (user_input == "fireplace"))
        {
            cout << "Bandit gets too close to the fireplace and gets burned." << endl << endl;
            Bandit.UPDATE_SCORE(-1);
            noof_moves = noof_moves + 2;
        }
        else if ((current_location == &location[9]) && (user_input == "drink"))
        {
            cout << "Bandit pours a drink and gives it a taste. Very bitter, yuck." << endl << endl;
            Bandit.UPDATE_SCORE(-1);
            noof_moves = noof_moves + 2;
        }
        else if ((current_location == &location[13]) && (user_input == "drawer") && (Bandit.GET_KEY_STATUS() == false))
        {
            cout << "Bandit checks the bedside drawer, and finds a big key. Perhaps this opens something outside." << endl << endl;
            Bandit.UPDATE_KEY();
            Bandit.UPDATE_SCORE(1);
            noof_moves++;
        }
        else if ((current_location == &location[14]) && (user_input == "search") && (Bandit.GET_EARRINGS_STATUS() == false))
        {
            cout << "Bandit climbs onto the counter, and finds a pair of earrings." << endl;
            cout << "Don't mind if I do." << endl << endl;
            Bandit.UPDATE_EARRINGS();
            Bandit.UPDATE_SCORE(2);
            noof_moves++;
        }
        else if ((current_location == &location[16]) && (user_input == "bat") && (Bandit.GET_BAT_STATUS() == false))
        {
            cout << "Bandit grabs the baseball bat. This should come in handy." << endl << endl;
            Print_Bat();
            Bandit.UPDATE_BAT();
            Bandit.UPDATE_SCORE(2);
            noof_moves++;
        }
        else if ((current_location == &location[18]) && (user_input == "bat") && (Bandit.GET_BAT_STATUS() == true) && (Bandit.GET_BOX_STATUS() == false))
        {
            cout << "Bandit hits the jewelry box with the bat, and finds a collection of rings." << endl << endl;
            Bandit.UPDATE_BOX();
            Bandit.UPDATE_SCORE(3);
            noof_moves++;
        }
        else
        {
            next_location = current_location->MOVE_TO_ROOM(user_input);
            if (next_location != current_location)
            {
                noof_moves++;
                current_location = next_location;
            }
        }
        cout << "Bandit is currently at:" << endl << endl;
    }

    // ending
    current_location = &location[0];
    current_location->PRINT_ROOM();
    current_location->PRINT_CONNECTIONS();
    cout << "==============================" << endl;
    cout << "Heading back to big boss Scraps..." << endl;
    int final_score = Bandit.GET_SCORE();
    Print_Ending(final_score);

    delete[] location;

    return 0;
}

void Print_Raccoon()
{
    // The following ASCII art of a raccoon in a garbage can was adapted from:
    // https://asciiart.website/art/6078

    cout << "       ,       ," << endl;
    cout << "      ( \\     / (" << endl;
    cout << "      \\  '---'  /" << endl;
    cout << "      /.--. .--,\\   .-'''-," << endl;
    cout << "     /\\_(o) (o)_/\\ /\\ | /  \\" << endl;
    cout << " __.-.___(_c_)_.-./\\ \\ / / /)" << endl;
    cout << "(__(((_________)))__--''/ / /" << endl;
    cout << " |  ||  ||  ||  ||  ||   / )" << endl;
    cout << " |  ||  ||  ||  ||  ||   |/" << endl;
    cout << " |  ||  ||  ||  ||  ||   '" << endl;
    cout << " \\  ||  ||  ||  ||  ||" << endl;
    cout << "  \\ ||  ||  ||  |.- -'''- -._" << endl;
    cout << "  /\\||  ||  ||  ;            :" << endl;
    cout << " |  ||  ||  || :      __      ;" << endl;
    cout << " |  ||  ||  ||:      (  (      :" << endl;
    cout << " |  ||  ||  ||;               ." << endl;
    cout << " |  ||  ||  || ,             ," << endl;
    cout << " .,_c,__.,__ldb__'- -,..,- -' " << endl << endl;
}

void Print_Bat()
{
    // The following ASCII art of a baseball bat was adapted from:
    // https://asciiart.website/art/3877

    cout << "     _        ____                                       __" << endl;
    cout << "    / \\     .'    '.        ____......------\"\"\"\"\"\"\"\"`````  `\\" << endl;
    cout << "   |   `::-/'-....-'\\--\"\"```                                 |" << endl;
    cout << "   |    :: |        |                                        |" << endl;
    cout << "   |   ,:'-\\.-''''-./--..___                                /" << endl;
    cout << "jgs \\_/     '.____.'        ````````````\"\"\"\"\"\"\"------------'" << endl << endl;
}


// TO DO: FIX HELP COMMAND
void Print_Help()
{
    cout << "Bandit has called for help." << endl << endl;
    int rng;
    rng = rand() % 3;
    if (rng == 0)
    {
        cout << "Scraps (Boss): You can dig in the front yard and backyard. Maybe you can try your luck there." << endl;
    }
    else if (rng == 1)
    {
        cout << "Scraps (Boss): There may be a useful tool you can find inside the house to use elsewhere." << endl;
    }
    else if (rng == 2)
    {
        cout << "Scraps (Boss): People sometimes put keys in bedroom drawers." << endl;
    }
    cout << endl;
}

void Print_Moves_Remaining()
{
    cout << "Bandit looked up at the sky." << endl << endl;
    int moves_remaining = max_moves - noof_moves;
    if (moves_remaining == 1)
    {
        cout << "Scraps (Boss): You have " << max_moves - noof_moves << " minute (move) until dawn." << endl;
    }
    else
    {
        cout << "Scraps (Boss): You have " << max_moves - noof_moves << " minutes (moves) until dawn." << endl;
    }
    cout << endl;
}

void Print_Ending(int final_score)
{
    cout << "It is now dawn. Bandit reports back to big boss Scraps about the raid." << endl << endl;
    cout << "Scraps (Boss): Bandit, you're back!" << endl;
    if (final_score < 10)
    {
        cout << "That was rough, but not bad for a first-time raider. I will think twice next time before putting you on the next mission." << endl;
    }
    else if (final_score < 25)
    {
        cout << "Good work. I will let you know when the next mission is." << endl;
    }
    else
    {
        cout << "You are something special, my friend. You will be my first call for the next mission." << endl;
    }
    cout << endl;
    cout << "You ended with " << final_score << " points!" << endl << endl;
    cout << "=========================================" << endl;
    cout << "  Thank you for playing Raccoon Raider!" << endl;
    cout << "=========================================" << endl << endl;
}