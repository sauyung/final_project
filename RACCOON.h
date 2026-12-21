#ifndef RACCOON_H
#define RACCOON_H

#include <string>
#include <vector>
using namespace std;

class RACCOON
{
    public:
        RACCOON(string name = "Bandit");
        void UPDATE_SCORE(int added_score);
        bool GET_BAT_STATUS();
        bool GET_KEY_STATUS();
        bool GET_CAR_STATUS();
        bool GET_CASH_STATUS();
        bool GET_EARRINGS_STATUS();
        bool GET_BOX_STATUS();
        int GET_SCORE();
        void UPDATE_BAT();
        void UPDATE_KEY();
        void UPDATE_CAR();
        void UPDATE_BOX();
        void UPDATE_EARRINGS();
        void UPDATE_CASH();
        void PRINT_SCORE();

    private:
        string name;
        int score;
        bool has_bat;
        bool has_key;
        bool broke_car;
        bool broke_box;
        bool has_earrings;
        bool has_jewelery;
        bool has_cash;
};

#endif