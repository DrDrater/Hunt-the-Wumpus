#include "entity.h"
#include <string>
#pragma once

class wumpus: public entity{ // A creature that's in the cave. The player must kill it with an arrow
    public:
        bool alive = true;
        wumpus(){
            this-> entity_id = 4;
            this-> senses = "You smell a Wumpus";
        };
};
