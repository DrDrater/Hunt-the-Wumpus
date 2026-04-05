#include "entity.h"
#include <string>
#pragma once

class pit: public entity{ // A pit which the player can fall into
    public:
        pit(){
            this-> entity_id = 2;
            this-> senses = "You feel a breeze";
        }
};
