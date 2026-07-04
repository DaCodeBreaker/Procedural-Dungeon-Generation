#pragma once

#include <unordered_map>
#include <vector>
#include <iostream>
#include <random>
#include <stack>
#include <algorithm>




struct Cell{
    int row;
    int col;
    bool visited=false;
    int type=0;

};
struct Room{
    int type;
    int fcount1;
    int fcount2;
    int fcount3;
    int fcount4;

};

struct Walker{
    int row=1;
    int col=1;
    std::stack<Cell> history;
};

struct Connector{
    int row;
    int col;
    int region1;
    int region2;
};
struct Ddata{
    std::vector <Connector> connectors;
    std::vector <Cell> dead_ends;
};
extern std::mt19937 rng;

std::vector<std::vector<int>> Generate_Dungeon(int attempts,int wallsize,int cellrows,int cellcols,int pruneno, int corridorwidth);
void reinitialise_variables(std::vector<std::vector<int>> &grid,int &rid,Walker &walker,bool &maze_end,bool &doors_end,std::vector<Cell> dead_ends,int rows_,int cols_,int attempts);
void prune_dead(std::vector<std::vector<int>> &grid,Cell dead);
std::vector<Cell> find_neighbours(std::vector<std::vector<int>> &grid,int i,int j);
bool move(Walker &walker,std::vector<std::vector<int>> &grid,std::vector<char> &posdirs,int index,int rows_,int cols_);
int create_rooms(std::vector<std::vector<int>> &grid,int attempts,int rows_,int cols_);
void unionsize(int r1,int r2,std::vector<int> &parents,std::vector<int> &size);
std::vector<Connector> choose_doors(std::vector<Connector> &connectors,int rno);
int finduparent(int r1,std::vector<int> &parents);
void add_doors_to_tilemap(std::vector<std::vector<int>> &grid,std::vector<Connector> doors);
Ddata find_connectors_and_dead_ends(std::vector<std::vector<int>> &grid,int rows_,int cols_);
std::vector<std::vector<int>> Modify_Grid(std::vector<std::vector<int>> &grid,int corridorwidth,int rows_,int cols_);