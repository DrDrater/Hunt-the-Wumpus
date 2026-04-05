#include <iostream>
#include <random>
#include "Game.h"
#include "player.h"
#include "pit.h"
#include "bats.h"
#include "wumpus.h"
#include "arrows.h"
#include <graphics.h>
#include "config.h"
#include <string>
using namespace graphics;

int Node::next_id = 0; // for each Node's id

Node*** create_cave(int size){ // creates the cave and returns a 2D pointer array
    Node*** cave = new Node**[size];
    // for the computation of the node's cordinates
    float grid_start = 50.0f;
    float grid_size = 700.0f;
    float cell_size = grid_size / size;          // 140 for 5x5 and 116.67 for 6x6
    float cell_center_offset = cell_size / 2.0f;

    for(int i = 0; i < size; i++) { // creates a temporary 2-dimentional pointer array
        cave[i] = new Node*[size];
        for(int j = 0; j < size; j++) {
            float x = grid_start + cell_center_offset + j * cell_size;
            float y = grid_start + cell_center_offset + i * cell_size;
            cave[i][j] = new Node(x, y);
        }
    }

    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) {
            if(i > 0) cave[i][j]-> set_north( cave[i-1][j] ) ;   // connects with the node on the north (if it exists)
            if(i < size-1) cave[i][j]-> set_south(cave[i+1][j]); // connects with the node on the south (if it exists)
            if(j > 0) cave[i][j]-> set_west(cave[i][j-1]);       // connects with the node on the west (if it exists)
            if(j < size-1) cave[i][j]-> set_east(cave[i][j+1]);  // connects with the node on the east (if it exists)
        }
    } // connects all the nodes

    return cave; // returns the cave array
 };

 // Spawns all the entities on the grid randomly
 Node* spawn_entities(Node*** cave, int size){ // Normal difficulty: 5x5 grid, 2 bottomless pits, 2 super-bats, 3 arrows
     random_device rd; // generates seed            Hard difficulty: 6x6 grid, 3 bottomless pits, 3 super-bats, 4 arrows
     mt19937 gen(rd());  // generates number sequence based on seed
     uniform_int_distribution<int> dis(0, size - 1); // range of numbers

    int random_x = dis(gen); // generate random cordinates
    int random_y = dis(gen);
    while(cave[random_x][random_y]-> entity_on_node != NULL){ // if node is empty -> spawn player
        random_x = dis(gen); // generate random cordinates
        random_y = dis(gen);
    }
    cave[random_x][random_y]-> entity_on_node = new player(); // Spawn Player
    Node* start = cave[random_x][random_y]; // node where the player spawns in

    for (int i = 0; i < size-3; i++){
        random_x = dis(gen); // generate random cordinates
        random_y = dis(gen);
        while(cave[random_x][random_y]-> entity_on_node != NULL){ // if node is empty -> spawn bottomless pits
            random_x = dis(gen); // generate random cordinates
            random_y = dis(gen);
        }
        cave[random_x][random_y]-> entity_on_node = new pit(); // Spawn Pits
    }

    for (int i = 0; i < size-3; i++){
        random_x = dis(gen); // generate random cordinates
        random_y = dis(gen);
        while(cave[random_x][random_y]-> entity_on_node != NULL){ // if node is empty -> spawn super-bats
            random_x = dis(gen); // generate random cordinates
            random_y = dis(gen);
        }
        cave[random_x][random_y]-> entity_on_node = new bats(); // Spawn Bats
    }

    random_x = dis(gen); // generate random cordinates
    random_y = dis(gen);
    while(cave[random_x][random_y]-> entity_on_node != NULL){ // if node is empty -> spawn Wumpus
        random_x = dis(gen); // generate random cordinates
        random_y = dis(gen);
    }
    cave[random_x][random_y]-> entity_on_node = new wumpus(); // spawn Wumpus

    random_x = dis(gen); // generate random cordinates
    random_y = dis(gen);
    while(cave[random_x][random_y]-> entity_on_node != NULL){ // if node is empty -> spawn Wumpus
        random_x = dis(gen); // generate random cordinates
        random_y = dis(gen);
    }
    cave[random_x][random_y]-> entity_on_node = new arrows(); // Spawn Arrows


    return start; // returns the start node
};

int Game::player_movement(Node* random_node){ // when the player goes to a node with bats on it
    int id = -1;

    if(random_node-> entity_on_node != nullptr){
        if(random_node-> entity_on_node-> entity_id == 0) id = 0; // arrows
        else if (random_node-> entity_on_node-> entity_id == 1) id = 1; // in case the players is teleported on the very node he already is
        else if (random_node-> entity_on_node-> entity_id == 2) id = 2; // pit
        else if (random_node-> entity_on_node-> entity_id == 3) id = 3; // bats again
        else if (random_node-> entity_on_node-> entity_id == 4) id = 4; // Wumpus
    }
    return id; // when there is nothing on the node
}

void Game::player_senses(Node* current_node){ // adds the senses strings in the display_messages
    Node* neighbors[4] = { // makes a quick list of the current node's neighbors
        current_node-> get_north(),
        current_node-> get_south(),
        current_node-> get_east(),
        current_node-> get_west(),
    };

    for(Node* node : neighbors){ // for each of the neighbors
        if(node == nullptr || node->entity_on_node == nullptr) continue;
        if(!node-> entity_on_node-> senses.empty()){
            display_messages.push_back(node-> entity_on_node-> senses);
        }
    }
}

void cave_destruction(Node*** cave, int size){ // tool for the destruction of all nodes in the cave
    //cout << "Initiate Cave Destruction\n"; // DEBUG
    for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (cave[i][j]-> entity_on_node != nullptr) {
                    delete cave[i][j]-> entity_on_node; // deletes the entity on the node
                }
                delete cave[i][j]; // deletes the node itself
            }
            delete[] cave[i]; // deletes the line of the array
        }
        delete[] cave; // finally deletes the cave
        //cout << "Cave blown to bits B-) \n"; // DEBUG
}

void Game::drawText(){ // draws every display message on the canvas
    if(display_messages.empty()) return ; // if display_messages is empty then do nothing

    Brush br;
    br.fill_color[0] = 1.0;
    br.fill_color[1] = 1.0;
    br.fill_color[2] = 1.0;
    setFont(string(ASSET_PATH) + "Comic_Sans_MS.ttf");
    float nl_space = 0.0f; // the distance between each line of text
    for(int i = 0; i < display_messages.size(); i++){ // draws all the messages on the canvas. Each one on a different line
        graphics::drawText(800.0f, 60.0f + nl_space, 18.0f, display_messages[i], br);
        //cout << "DEBUG display_message: [" << display_messages[i] << "]" << endl; //DEBUG
        nl_space += 20.0f;
    }
}

void Game::draw(){
    if (cave == nullptr) {
        //cout << "ERROR: cave is nullptr!" << endl; // DEBUG
        return;
    }

    Brush cave_br;
    cave_br.texture = string(ASSET_PATH) + "cave_real.png";
    drawRect(CANVAS_WIDTH/2.0, CANVAS_HEIGHT/2.0, CANVAS_WIDTH, CANVAS_HEIGHT, cave_br); // draws the cave background


    Brush br1;
    br1.fill_color[0] = 20.4f; // xrwma
    br1.fill_color[1] = 10.2f;
    br1.fill_color[2] = 0.0f;
    br1.outline_opacity = 0.0f; // diafania

    for (int i = 50.0; i <=750.0; i += cell_size){
        drawRect(i, 400.0, 5.0, 700.0, br1); //Horizontal lines
        drawRect(400.0, i, 700.0, 5.0, br1); //Vertical lines
    }

    //std::cout << "Drawing nodes..." << std::endl; // DEBUG
    for (int i = 0; i < GRID_SIZE; i++) { // draws the nodes on the canvas (in case of debugging mode, all the entities are visible)
        for (int j = 0; j < GRID_SIZE; j++) {
            if (cave[i][j] != nullptr) {
                cave[i][j]-> draw();
            }
        }
    }
    Game::drawText(); // calls the drawText function
}

void Game::init() {
    //std::cout << "running init()\n"; // DEBUG
    cave = create_cave(GRID_SIZE);
    //std::cout << "cave created successfully\n"; // DEBUG
    player_location = spawn_entities(cave, GRID_SIZE);
    //std::cout << "entities spawned\n"; // DEBUG
    player_senses(player_location); // Runs the player_senses function for the first time based on the player's spawn location
    if (GRID_SIZE == 5) { // initializes the width/height of all cells based on the size of the grid
        cell_size = 140.0;
    }
    else if(GRID_SIZE == 6){
        cell_size = 116.67;
    }
}

Node* Game::aim_bow(Node* direction, int i){ // finds if the Wumpus is in the direction the player is aiming.
    Node* target = nullptr;
    if (direction == nullptr) return nullptr;
    if(direction-> entity_on_node != nullptr &&
        direction-> entity_on_node-> entity_id == 4){ // if the wumpus is right next to the player
        return direction;
    }
    switch (i) {
        case 0: // if the user aims on the north neighbor
            target = direction-> get_north();
            while(target != nullptr
                && target-> get_north() != nullptr
                && (target-> entity_on_node == nullptr
                    || target-> entity_on_node-> entity_id != 4)){
                target = target-> get_north();
            }
            break;
        case 1: // if the user aims on the south neighbor
            target = direction-> get_south();
            while(target != nullptr
                && target-> get_south() != nullptr
                && (target-> entity_on_node == nullptr
                    || target-> entity_on_node-> entity_id != 4)){
                target = target-> get_south();
            }
            break;
        case 2: // if the user aims on the east neighbor
            target = direction-> get_east();
            while(target != nullptr
                && target-> get_east() != nullptr
                && (target-> entity_on_node == nullptr
                    || target-> entity_on_node-> entity_id != 4)){
                target = target-> get_east();
            }
            break;
        case 3: // if the user aims on the west neighbor
            target = direction-> get_west();
            while(target != nullptr
                && target-> get_west() != nullptr
                && (target-> entity_on_node == nullptr
                    || target-> entity_on_node-> entity_id != 4)){
                target = target-> get_west();
            }
            break;
    }
    return target;
}

bool Game::shoot_arrow(Node* target){ // shoots 1 arrow and checks if it hit the Wumpus
    if(target == nullptr) return false;
    if(target-> entity_on_node != nullptr && target-> entity_on_node-> entity_id == 4){ // if the arrow hit the Wumpus then return true
        return true;
    }
    return false;
}

void Game::update(){
    if (end_state) return; // if an end state is reached then stop the update loop

    random_device rd; // generates seed
    mt19937 gen(rd());  // generates number sequence based on seed
    uniform_int_distribution<int> dis(0, GRID_SIZE-1); // range of numbers

   int random_x; // generate random cordinates
   int random_y;

    graphics::MouseState mouse;
    graphics::getMouseState(mouse);

    Node* neighbors[4] = { // makes a quick list of the starting node's first
        player_location-> get_north(),
        player_location-> get_south(),
        player_location-> get_east(),
        player_location-> get_west(),
    };

    if (arrows == 0){
        display_messages.push_back("You run out of arrows. GAME OVER");
        //cout << "You run out of arrows. GAME OVER\n"; // DEBUG
        end_state = true;
    }

    if (mouse.button_left_pressed) { // // when the user left clicks on a cell
        display_messages.clear();
        float mouse_x = windowToCanvasX(mouse.cur_pos_x);  // converts the mouse location to canvas cordinates
        float mouse_y = windowToCanvasY(mouse.cur_pos_y);
        for(int i = 0; i < 4; i++){ // parses the neighbors
            if (neighbors[i] == nullptr) continue; // if there's a non-existant neighbor -> ignore it

            // bool variables that calculate if the cursor is inside the cell based on the formula that's given in paragraph 5.1
            bool inside_x = (neighbors[i]-> cords_x - (cell_size / 2.0f) <= mouse_x) && (mouse_x <=neighbors[i]-> cords_x + (cell_size / 2.0f));
            bool inside_y = (neighbors[i]-> cords_y - (cell_size / 2.0f) <= mouse_y) && (mouse_y <=neighbors[i]-> cords_y + (cell_size / 2.0f));

            if (inside_x && inside_y) { // if the mouse is clicked inside the cell
                int clicked_node = player_movement(neighbors[i]);
                if(clicked_node == 2){ // in case of a bottomless pit
                    display_messages.push_back("You fell into a bottomless pit. GAME OVER");
                    //cout << "You fell into a bottomless pit. GAME OVER\n"; // DEBUG
                    end_state = true;
                    break;
                }
                else if(clicked_node == 3){ // in case of a group of bats
                    random_x = dis(gen); // generate random cordinates
                    random_y = dis(gen);
                    Node* tp_location = this-> cave[random_x][random_y]; // random location that the bats teleport the player
                    if (tp_location == nullptr){
                        continue;
                    }
                    display_messages.push_back("You stampled upon a group of super bats. You have been teleported to a random location");
                    //cout << "You stampled upon a group of super bats. You have been teleported to a random location\n"; //DEBUG
                    int tp_outcome = player_movement(tp_location); //runs the tp_outcome() function
                    if (tp_outcome == 0) { //arrows
                        arrows = GRID_SIZE - 2;
                        display_messages.push_back("You got teleported and found " + to_string(GRID_SIZE - 2) + " arrows. Use them to kill the Wumpus");
                        //cout << "You got teleported and found " << (GRID_SIZE - 2) << " arrows. Use them to kill the Wumpus\n"; //DEBUG
                        tp_location-> entity_on_node = nullptr;
                        tp_location-> entity_on_node = player_location-> entity_on_node; // copies the player to the neighbor cell
                        player_location-> entity_on_node = nullptr; // clears the player from the starting potision
                        player_location = tp_location; // updates the player_location variable
                        break;
                    }
                    else if (tp_outcome == 2) { //pit
                        display_messages.push_back("You got teleported into a bottomless pit. GAME OVER");
                        //cout << "You got teleported into a bottomless pit. GAME OVER\n"; //DEBUG
                        end_state = true;
                        break;
                    }
                    else if(tp_outcome == 3){ //bats (again)
                        display_messages.push_back("You got teleported to a group of bats again");
                        //cout << "BATS AGAIN! TELEPORTING...\n"; //DEBUG
                        while(tp_outcome != -1){ // keep looking for a random node that doesn't have bats on it
                            random_x = dis(gen); // generate random cordinates
                            random_y = dis(gen);
                            tp_outcome = player_movement(cave[random_x][random_y]);
                            tp_location = cave[random_x][random_y];
                        }
                        if (tp_outcome == 1) break; // if the player ends up on the same node they are already on don't do anything
                        tp_location -> entity_on_node = player_location-> entity_on_node; // else copies the player to the neighbor cell
                        player_location-> entity_on_node = nullptr; // clears the player from the starting potision
                        player_location = tp_location; // updates the player_location variable
                        break;
                    }
                    else if (tp_outcome == 4) { //wumpus
                        display_messages.push_back("You got teleported to the Wumpus. GAME OVER");
                        //cout << "You got teleported to the Wumpus. GAME OVER\n"; //DEBUG

                        end_state = true;
                        break;
                    }
                    else{
                        if (tp_outcome == 1) continue; // just in case the random location is the one the player is already on
                        tp_location-> entity_on_node = player_location-> entity_on_node ;
                        player_location-> entity_on_node = nullptr;
                        player_location = tp_location;
                    }
                }
                else if(clicked_node == 4){ // in case of the Wumpus
                    display_messages.push_back("The Wumpus got you. GAME OVER");
                    //cout << "The Wumpus got you. GAME OVER\n"; ..DEBUG
                    end_state = true;
                    break;
                }
                else if(clicked_node == 0){ // in case of arrows
                    arrows = GRID_SIZE - 2;
                    display_messages.push_back("You found " + to_string(GRID_SIZE - 2) + " arrows. Use them to kill the Wumpus");
                    //cout << "You found " << (GRID_SIZE - 2) << " arrows. Use them to kill the Wumpus\n"; //DEBUG
                    neighbors[i]-> entity_on_node = nullptr; // deletes the arrows
                    neighbors[i]-> entity_on_node = player_location-> entity_on_node; // copies the player to the neighbor cell
                    player_location-> entity_on_node = nullptr; // clears the player from the starting potision
                    player_location = neighbors[i]; // updates the player_location variable
                    break;
                }
                else if(clicked_node == -1){ // if there's nothing
                    neighbors[i]-> entity_on_node = player_location-> entity_on_node; // copies the player to the neighbor cell
                    player_location-> entity_on_node = nullptr; // clears the player from the starting potision
                    player_location = neighbors[i]; // updates the player_location variable
                    break;
                }
            }
        }
        player_senses(player_location); // runs player_senses after every move
    }
    else if(mouse.button_right_pressed){ // when the user right clicks on a cell
        display_messages.clear();
        float mouse_x = windowToCanvasX(mouse.cur_pos_x);  // converts the mouse location to canvas cordinates
        float mouse_y = windowToCanvasY(mouse.cur_pos_y);
        for(int i = 0; i < 4; i++){ // parses the neighbors
            if (neighbors[i] == nullptr) continue; // if there's a non-existant neighbor -> ignore it

            // bool variables that calculate if the cursor is inside the cell based on the formula that's given in paragraph 5.1
            bool inside_x = (neighbors[i]-> cords_x - (cell_size / 2.0f) <= mouse_x) && (mouse_x <=neighbors[i]-> cords_x + (cell_size / 2.0f));
            bool inside_y = (neighbors[i]-> cords_y - (cell_size / 2.0f) <= mouse_y) && (mouse_y <=neighbors[i]-> cords_y + (cell_size / 2.0f));

            if (inside_x && inside_y) { // if the mouse is clicked inside the cell
                if (arrows > 0) { // checks if the player has any arrows
                    Node* aim_direction = aim_bow(neighbors[i], i);
                    if(shoot_arrow(aim_direction)){ // if the player killed the Wumpus then end the update loop
                        display_messages.push_back("You got the Wumpus. YOU WIN!!!");
                        //cout << "YOU GOT THE WUMPUS. YOU WIN!!!\n"; //DEBUG
                        end_state = true;
                    }
                    else { // if he missed lower the amount of arrows by 1
                        //cout << "You missed\n";
                        arrows-- ;
                        display_messages.push_back("You missed. " + to_string(arrows) + " remaining");
                    }
                }
            }
        }
    }
}

Game::Game() {
    cave = nullptr;
    player_location = nullptr;
    end_state = false;
    arrows = -1;
}

Game::~Game() {
    if (cave != nullptr) cave_destruction(cave, GRID_SIZE);
} // the game's destructor calls the cave's destructor
