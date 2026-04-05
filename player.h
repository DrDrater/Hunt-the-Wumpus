#pragma once
#include "entity.h"

class player: public entity{ // The player
    public:
        player(){
            this-> entity_id = 1;
        }
};
