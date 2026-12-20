#include<iostream>
#include<vector>
#include<cstddef>
#include<random>
#include<chrono>

//Powershell MineSweeper. A very simple C++ task by Lumieremoira.
//Two vector.One for real minefield, the other for display.
std::vector<std::vector<int>> Minefield;
std::vector<std::vector<int>> Revealed_Minefield;

//Show the Minefield of Revealed_Minefield with one fuction.
//State code: 1000 = Unrevealed(X); 1001 = Flag(F); -1 = Mine(B); 0 = Empty place(-)
void OutputCompleteMap(std::vector<std::vector<int>> using_map){
    //Show the index of each row of column
    std::cout << "  ";
    for(size_t i=0;i<using_map[0].size();i++){
        if(i<10) std::cout << "\033[2m" << i << "\033[0m ";
        else std::cout << "\033[2m" << i << "\033[0m";
    }
    std::cout << std::endl;
    for(size_t i=0;i<using_map.size();i++){
        if(i<10) std::cout << "\033[2m" << i << "\033[0m ";
        else std::cout << "\033[2m" << i << "\033[0m";
        for(size_t j=0;j<using_map[0].size();j++){
            switch(using_map[i][j]){
                case 1000:
                std::cout << "X ";break;
                case 1001:
                std::cout << "F ";break;
                case 1002:
                std::cout << "\033[46mF\033[0m ";break;
                case 0:
                std::cout << "\033[2m-\033[0m ";break;
                case -1:
                std::cout << "\033[41mB\033[0m ";break;
                case 1:
                std::cout << "\033[94m" << using_map[i][j] << "\033[0m ";break;
                case 2:
                std::cout << "\033[32m" << using_map[i][j] << "\033[0m ";break;
                case 3:
                std::cout << "\033[31m" << using_map[i][j] << "\033[0m ";break;
                default:
                std::cout << "\033[33m" << using_map[i][j] << "\033[0m ";break;
            }
        }
        std::cout << std::endl;
    }
}

//This function will be executed only once.
void CalculateMineArea(std::vector<std::vector<int>> &using_map){
    for(int i=0;i<(int)using_map.size();i++){
        for(int j=0;j<(int)using_map[0].size();j++){
            if (using_map[i][j]!=0) continue;
            int MineCounter = 0;
            for(int dx=-1;dx<=1;dx++){
                for(int dy=-1;dy<=1;dy++){
                    if(dx==0&&dy==0) continue;
                    if((i+dx)<0||(i+dx)>=(int)using_map.size()||(j+dy)<0||(j+dy)>=(int)using_map[0].size()) continue;
                    if(using_map[i+dx][j+dy]==-1) MineCounter += 1;
                }
            }
            using_map[i][j] = MineCounter;
        }
    }
}

//6.2-Sol teaches me this flood fill method.
void reveal(int x,int y){
    if(x<0||x>=(int)Minefield.size()||y<0||y>=(int)Minefield[0].size()) return;
    if(Revealed_Minefield[x][y]!=1000) return;
    Revealed_Minefield[x][y] = Minefield[x][y];
    if(Minefield[x][y]!=0)return;
    for(int dx=-1;dx<=1;dx++){
        for(int dy=-1;dy<=1;dy++){
            if(dx==0&&dy==0) continue;
            reveal(x+dx,y+dy);
        }
    }
}

int steps = 1;
int mines_in_flag = 0;
int numbersOfMine;//!important
void revealAllMines(){ //Two fuction calls this.
    for(size_t i=0;i<Minefield.size();i++){
        for(size_t j=0;j<Minefield[0].size();j++){
            if(Minefield[i][j]==-1) Revealed_Minefield[i][j]=-1;
        }
    }
}

//This function examines every pos in Revealed_Minefield and figure out the possible pos of a mine
void examineForAHint(){
    for(size_t i=0;i<Revealed_Minefield.size();i++){
        for(size_t j=0;j<Revealed_Minefield[0].size();j++){
            std::vector<std::vector<int>> hint_Position;
            int unrevealed = 0;
            int flagged = 0;
            if(Revealed_Minefield[i][j]==0||Revealed_Minefield[i][j]==1000||
                Revealed_Minefield[i][j]==1001||Revealed_Minefield[i][j]==1002) continue;
            for(int dx=-1;dx<=1;dx++){
                for(int dy=-1;dy<=1;dy++){
                    if(dx==0&&dy==0) continue;
                    if(((int)i+dx)<0||((int)i+dx)>=(int)Revealed_Minefield.size()||((int)j+dy)<0||((int)j+dy)>=(int)Revealed_Minefield[0].size()) continue;
                    if(Revealed_Minefield[i+dx][j+dy]==1000){
                        unrevealed++;
                        hint_Position.push_back({(int)i+dx,(int)j+dy});
                    }
                    if(Revealed_Minefield[i+dx][j+dy]==1001||Revealed_Minefield[i+dx][j+dy]==1002) flagged++;
                }
            }
            if(Revealed_Minefield[i][j]==unrevealed+flagged){
                for(size_t k=0;k<hint_Position.size();k++){
                    Revealed_Minefield[hint_Position[k][0]][hint_Position[k][1]] = 1002;
                    steps++;
                }
            }
        }
    }
}

bool doHint = false;
int MineSweeperMain(){ //The main fuction of game which keeps the game's running.
    //Transfer 1002->1001(Hinted-Flagged -> Flagged)
    if(doHint==true){
        for(int i=0;i<(int)Minefield.size();i++){
            for(int j=0;j<(int)Minefield.size();j++){
                if(Revealed_Minefield[i][j]==1002){
                    Revealed_Minefield[i][j] = 1001; 
                    mines_in_flag++;
                }
            }
        }
    }
    int run_x,run_y,mode;
    bool Win = true;
    std::cout << "Command:";
    std::cin >> run_x >> run_y >> mode;
    while(run_x<0||run_x>=(int)Minefield.size()||run_y<0||run_y>=(int)Minefield[0].size()||
    mode<0||mode>2){
        std::cout << "Invalid input.Try again.\n" << "Command:";
        std::cin >> run_x >> run_y >> mode;
    }
    if(mode==0){
        doHint = false;
        if(Minefield[run_x][run_y]==-1){ //The game fails.
            std::cout << "You pressed the mine.Game over in " << steps << " steps" << std::endl;
            //Draw every hidden mine like Microsoft minesweeper did.
            revealAllMines();
            OutputCompleteMap(Revealed_Minefield);
            return 0;
        }
        else{
            reveal(run_x,run_y);
        } 
        steps++;
    }
    else if(mode==1){ //Render the condition of flag of unflag.
        doHint = false;
        if(Revealed_Minefield[run_x][run_y]==1000){
            Revealed_Minefield[run_x][run_y] = 1001;
            if(Minefield[run_x][run_y]==-1)mines_in_flag++;
        }
        else if(Revealed_Minefield[run_x][run_y]==1001){
            Revealed_Minefield[run_x][run_y] = 1000;
            if(Minefield[run_x][run_y]==-1)mines_in_flag--;
        }
        steps++;
    }
    else if(mode==2){ //Get a hint but also counts a move.
        examineForAHint();
        doHint = true;
    }
    if(mines_in_flag==numbersOfMine){
        for(size_t i=0;i<Minefield.size();i++){
            for(size_t j=0;j<Minefield[0].size();j++){
                if(Revealed_Minefield[i][j]==1000) Win = false;
            }
        }
        if(Win==true){ //The game wins.
            std::cout << "You have complete the game in " << steps << " steps.Congratulations!" << std::endl;
            OutputCompleteMap(Revealed_Minefield);
            return 0;
        }
    }
    OutputCompleteMap(Revealed_Minefield);
    return 1;
}

int main(void){
    //Get the random number;
    unsigned seed = static_cast<unsigned>(
        std::chrono::system_clock::now().time_since_epoch().count()
    );
    std::mt19937 engine(seed); 

    int N,M;//The size of minefield;
    //Here's two restrictions.
    std::cout << "Input the size of the map:";
    std::cin >> N >> M;
    while(N>30||M>30){
        std::cout << "The map is too big.Pick a smaller one." << std::endl;
        std::cout << "Input the size of the map:";
        std::cin >> N >> M;
    }

    std::cout << "Now Input the number of Mines:";
    std::cin >> numbersOfMine;
    while(numbersOfMine>N*M/3){
        std::cout << "There are too much mines.Please decrease the amount of them." << std::endl;
        std::cout << "Now Input the number of Mines:";
        std::cin >> numbersOfMine;
    }

    /*Print the whole minefield but the precis position of mines remain uncertain since the first reveal 
    has not yet started.*/
    for(int i=0;i<N;i++){
        std::vector<int> SingleLine;
        std::vector<int> SingleLineMineField;
        for(int j=0;j<M;j++){
            SingleLine.push_back(1000);
            SingleLineMineField.push_back(0);
        }
        Revealed_Minefield.push_back(SingleLine);
        Minefield.push_back(SingleLineMineField);
    }
    OutputCompleteMap(Revealed_Minefield);

    int initiate_X,initiate_Y;
    std::cout << "Input the coordinate you want to reveal" << std::endl;
    std::cout << "(X,Y,K) K=0 when reveal;K=1 when flag or unflag.The first attempt is fixed to reveal." << std::endl;
    std::cout << "Try to get a hint(input a letter 'A' from the second round)" << std::endl;
    std::cout << "Command:";
    std::cin >> initiate_X >> initiate_Y;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if(initiate_X<-1||initiate_X>=N||initiate_Y<-1||initiate_Y>=M){
        std::cout << "Wrong input.Please try again.";
        std::cin >> initiate_X >> initiate_Y;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    bool CheatMode = false;
    if(initiate_X==-1||initiate_Y==-1){ //Setting a debug mode.
        std::cout << "Enter the debug mode.We'll pick a random place to reveal." << std::endl;
        CheatMode = true;
        std::uniform_int_distribution<int> distX(0,N-1);
        initiate_X = distX(engine);
        std::uniform_int_distribution<int> distY(0,M-1);
        initiate_Y = distY(engine);
    }
    int initiate_place = initiate_X*M + initiate_Y;

    //Initiating the game by a part of Fisher–Yates Shuffle.
    //It's also 6.2-Sol who teaches me.Thanks her contribution.
    std::vector<int> Available;
    for(int i=0;i<N*M;i++){
    if(i != initiate_place)
        Available.push_back(i);
    }

    for(int i=0;i<numbersOfMine;i++){
        std::uniform_int_distribution<int> dist(0, Available.size()-1);
        int random_index = dist(engine);
        int random = Available[random_index];
        Minefield[random/M][random%M] = -1;
        std::swap(Available[random_index], Available.back());
        Available.pop_back();
    }

    CalculateMineArea(Minefield);
    reveal(initiate_X,initiate_Y); //First reveal.
    if(CheatMode==true) revealAllMines();
    OutputCompleteMap(Revealed_Minefield); 

    //Main game.
    int game_state = 1;
    while(game_state!=0){
        game_state = MineSweeperMain();
    }
    return 0;
}
