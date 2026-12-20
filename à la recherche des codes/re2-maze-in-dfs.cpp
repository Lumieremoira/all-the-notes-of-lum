#include<cstddef>
#include<cstdio>
#include<vector>
#include<stdio.h>

//A stack where storages all the positions with index 0&1,and pathway with four numbers(0&1)
//Ex.0,0,0,1 stands for up side useful.
//Everyposition is a node.
//When 0,0,0,0 - the last index become 0.Never pass in this way again.
std::vector<std::vector<int>> node_stack;

int mod4_cos_function(int a){ //Interesting function.Imitate the cosine behaviour.
    if(a%4==0) return 1;
    else if(a%4==1) return 0;
    else if(a%4==2) return -1;
    else if(a%4==3) return 0;
    return 2;
}

std::vector<int> DoNextStep(std::vector<std::vector<int>> maze_map,std::vector<std::vector<int>> &history_path){
    int getN = maze_map.size() - 1;
    int getM = maze_map[0].size() - 1;
    std::vector<int> lastRoad = history_path[history_path.size()-1];
    std::vector<std::vector<int>> Postion_list = {{0,0},{0,0},{0,0},{0,0}};

    /* (0,0) is a sentinel: it stands for "out of the map". It must always be a
       wall, otherwise the walk could leave the maze. */

    std::vector<int> new_path_prepare(7,0);

    if(history_path[history_path.size()-1][6]!=0){ //Save Complexity.
        for(int i=0;i<4;i++){
            if(history_path[history_path.size()-1][i+2]==1){
                //do a move here.Down-right-left-up.But the actual correspondence is not important.
                //0,1,2,3 -> 1,0,-1,0(x) while 0,1,2,3 -> 0,1,0,-1(y).
                new_path_prepare[0] = lastRoad[0]+mod4_cos_function(i);
                new_path_prepare[1] = lastRoad[1]+mod4_cos_function(i+3);
                history_path[history_path.size()-1][i+2] = 0;
                break;
            }
        }
    }

    if (new_path_prepare[0]>0)   Postion_list[3] = {new_path_prepare[0] - 1, new_path_prepare[1]}; // up
    if (new_path_prepare[0]<getN) Postion_list[0] = {new_path_prepare[0] + 1, new_path_prepare[1]}; // down
    if (new_path_prepare[1]>0)   Postion_list[2] = {new_path_prepare[0],new_path_prepare[1] - 1}; // left
    if (new_path_prepare[1]<getM) Postion_list[1] = {new_path_prepare[0], new_path_prepare[1] + 1}; // right

    for (int i=0;i<4;i++) {
        if(maze_map[Postion_list[i][0]][Postion_list[i][1]]!=0){
            new_path_prepare[i+2] = 1; //Usable. 
        }
    }
}