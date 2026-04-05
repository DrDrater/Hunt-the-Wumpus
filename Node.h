// This is the Node class header file
#pragma once
#include <iostream>
#include <cstddef>
#include <set>
#include "entity.h"
#include "config.h"
#include "graphics.h"

using namespace std;

class Node{

    private:
    static int next_id; // Dynamic ID

    public: // one Node for each direction
        int id;                             // ΠΡΟΒΛΗΜΑ 1!!!
        Node* n_node; // Node on the North
        Node* s_node; // Node on the South
        Node* e_node; // Node on the East
        Node* w_node; // Node on the West
        entity* entity_on_node; // the entity that resides on the node
        float cords_x; // the node's potision on the x axis
        float cords_y; // the node's potision on the y axis

    Node(float x = 0.0f, float y = 0.0f){
        id = next_id++ ; // each node will have a different ID
        n_node = NULL;  // the node's  neighbors
        s_node = NULL;
        e_node = NULL;
        w_node = NULL;
        entity_on_node = NULL; // the entity that resides on the node
        cords_x = x; // the Node's cordinates on the canvas
        cords_y = y;
    }// Constructor

     void set_north(Node* north){
         this-> n_node = north;
     }

    void set_south(Node* south){
         this-> s_node = south;
     }

    void set_east(Node* east){
         this-> e_node = east;
     }

    void set_west(Node* west){
         this-> w_node = west;
     }// setters

    Node* get_north(){
         return this-> n_node;
    }

    Node* get_south(){
         return this-> s_node;
    }

    Node* get_west(){
         return this-> w_node;
    }

    Node* get_east(){
         return this-> e_node;
    }// getters

    ~Node(){
        //cout << "Destructing Node "<< id <<'\n'; //DEBUG
    }// Destructor

    void update() {

    }

    void draw(){ // DRAWS ALL ENTITES FOR DEBBUGING PURPOSES
        graphics::Brush br; // 5x5 grid
        graphics:: Brush a_move; // available moves

        if(entity_on_node != nullptr){
            switch (this-> entity_on_node -> entity_id) {
                // case 0: // arrows
                //     br.fill_color[0] = 20.4f; // xrwma
                //     br.fill_color[1] = 10.2f;
                //     br.fill_color[2] = 0.0f;
                //     br.outline_opacity = 0.0f; // diafania
                //     graphics::drawDisk(cords_x, cords_y, 20.0f, br);
                //     //std::cout << "drawing arrows\n"; // DEBUG
                //     break;

                case 1: //player
                    br.fill_color[0] = 1.0f; // xrwma
                    br.fill_color[1] = 1.0f;
                    br.fill_color[2] = 1.0f;
                    br.outline_opacity = 0.0f; // diafania
                    graphics::drawRect(cords_x, cords_y, 50.0f, 50.0f, br);
                    //std::cout << "drawing player\n"; // DEBUG
                    break;

                // case 2: //pit
                //     br.fill_color[0] = 0.0f; // xrwma
                //     br.fill_color[1] = 0.0f;
                //     br.fill_color[2] = 0.0f;
                //     br.outline_opacity = 0.0f; // diafania
                //     graphics::drawDisk(cords_x, cords_y, 50.0f, br);
                //     //std::cout << "drawing pit\n"; // DEBUG
                //     break;

                // case 3: //bats
                //     br.fill_color[0] = 0.5f; // xrwma
                //     br.fill_color[1] = 0.0f;
                //     br.fill_color[2] = 0.5f;
                //     br.outline_opacity = 0.0f; // diafania
                //     graphics::drawRect(cords_x, cords_y, 50.0f, 50.0f, br);
                //     //std::cout << "drawing bats\n"; // DEBUG
                //     break;

                // case 4: // Wumpus
                //     br.fill_color[0] = 1.0f; // xrwma
                //     br.fill_color[1] = 0.0f;
                //     br.fill_color[2] = 0.0f;
                //     br.outline_opacity = 0.0f; // diafania
                //     graphics::drawRect(cords_x, cords_y, 50.0f, 50.0f, br);
                //     //std::cout << "drawing Wumpus\n"; // DEBUG
                //     break;
            }
        }
        float cell_size;

        if (GRID_SIZE == 5) {
            cell_size = 140.0f;
        }
        else if(GRID_SIZE == 6){
            cell_size = 116.67f;
        }

        if(this-> entity_on_node != nullptr && this-> entity_on_node-> entity_id == 1){
            if(this-> get_north() != nullptr){
                a_move.fill_color[0] = 20.4f; // xrwma
                a_move.fill_color[1] = 10.2f;
                a_move.fill_color[2] = 0.0f;
                a_move.fill_opacity = 0.2f; // diafania
                graphics::drawRect(get_north()-> cords_x, get_north()-> cords_y, cell_size, cell_size, a_move);
            }
            if(this-> get_south() != nullptr){
                a_move.fill_color[0] = 20.4f; // xrwma
                a_move.fill_color[1] = 10.2f;
                a_move.fill_color[2] = 0.0f;
                a_move.fill_opacity = 0.2f; // diafania
                graphics::drawRect(get_south()-> cords_x, get_south()-> cords_y, cell_size, cell_size, a_move);
            }
            if(this-> get_east() != nullptr){
                a_move.fill_color[0] = 20.4f; // xrwma
                a_move.fill_color[1] = 10.2f;
                a_move.fill_color[2] = 0.0f;
                a_move.fill_opacity = 0.2f; // diafania
                graphics::drawRect(get_east()-> cords_x, get_east()-> cords_y, cell_size, cell_size, a_move);
            }
            if(this-> get_west() != nullptr){
                a_move.fill_color[0] = 20.4f; // xrwma
                a_move.fill_color[1] = 10.2f;
                a_move.fill_color[2] = 0.0f;
                a_move.fill_opacity = 0.2f; // diafania
                graphics::drawRect(get_west()-> cords_x, get_west()-> cords_y, cell_size, cell_size, a_move);
            }
        }
    }

    void init(){

    }

};

// TO DO
// FTIA3E TIS UPOLOIPES KLASEIS KAI META PANE STHN MAIN
