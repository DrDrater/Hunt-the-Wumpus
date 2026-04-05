#pragma once
#include <iostream>
#include <string>
#include "graphics.h"
#include "config.h"
class entity{ // Entities that can spawn on the cave
    public:
        int entity_id; // id of entity (not sure if this is usefull)
        std::string senses;
        virtual ~entity(){
            //std::cout << "Destructing entity "<< entity_id << '\n'; //DEBUG
        }// Destructor
};
