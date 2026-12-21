#include <iostream>
using namespace std;

#include "RACCOON.h"

RACCOON::RACCOON(string name)
{
    this->name = name;
    this->score = 0;

    this->has_bat = false;
    this->has_key = false;
    this->broke_car = false;
    this->broke_box = false;
    this->has_cash = false;
    this->has_earrings = false;
    this->has_jewelery = false;
}

// TO DO
void RACCOON::UPDATE_SCORE(int added_score)
{
    this->score += added_score;
}

bool RACCOON::GET_BAT_STATUS()
{
    return this->has_bat;
}

bool RACCOON::GET_KEY_STATUS()
{
    return this->has_key;
}

bool RACCOON::GET_CAR_STATUS()
{
    return this->broke_car;
}

bool RACCOON::GET_CASH_STATUS()
{
    return this->has_cash;
}

bool RACCOON::GET_EARRINGS_STATUS()
{
    return this->has_earrings;
}

bool RACCOON::GET_BOX_STATUS()
{
    return this->broke_box;
}

int RACCOON::GET_SCORE()
{
    return this->score;
}

void RACCOON::UPDATE_BAT()
{
    this->has_bat = true;
}

void RACCOON::UPDATE_KEY()
{
    this->has_key = true;
}

void RACCOON::UPDATE_CAR()
{
    this->broke_car = true;
}

void RACCOON::UPDATE_BOX()
{
    this->broke_box = true;
}

void RACCOON::UPDATE_CASH()
{
    this->has_cash = true;
}

void RACCOON::UPDATE_EARRINGS()
{
    this->has_earrings = true;
}

void RACCOON::PRINT_SCORE()
{
    cout << "Bandit's current score is: " << this->score << endl << endl;
}