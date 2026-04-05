#pragma once
#include "Node.h"
#include <string>
#include <vector>

class Game{
    private:
        Node*** cave;
        Node* player_location;
        float cell_size;
        vector<std::string> display_messages;
    public:
        bool end_state;
        int arrows;
        int player_movement(Node* random_node);
        void player_senses(Node* current_node);
        Node* aim_bow(Node* direction, int i);
        bool shoot_arrow(Node* target);
        void drawText();
        void update();
        void draw();
        void init();
        Game();
        ~Game();
};

Node*** create_cave(int size);
Node* spawn_entities(Node*** cave, int size);
void cave_destruction(Node*** cave, int size);
