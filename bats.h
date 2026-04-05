#include "entity.h"
#include <string>
#pragma once

class bats: public entity{ // A group of bats that teleport the player to a random Node of the cave (even a bad one)
    public:
        bats(){
            this-> entity_id = 3;
            this-> senses = "You hear flapping";
        }
};
