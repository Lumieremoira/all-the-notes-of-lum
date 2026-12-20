#include<stdio.h>
#include<random>
#include<chrono>
#include<string>

int main(){
    //Initiate random number generator
    std::vector<std::vector<int>> Group_list;
    unsigned seed = static_cast<unsigned>(
        std::chrono::system_clock::now().time_since_epoch().count()
    );
    std::mt19937 engine(seed);  
    std::vector<int> UsableNumbersList = {1,2,3,4,5,6,7,8,9,10,
        11,12,13,14,15,16,17,18,
        19,20,21,22,23,24,25,26,
        27,28,29,30};

    int n;
    printf("Groups:");
    scanf("%d",&n);
    int N = 5*n;
    std::vector<int> UsableNumbers;
    for(int i=0;i<N;i++){
        UsableNumbers.push_back(UsableNumbersList[i]);
    }

    //Storages datas from number given by random index
    std::vector<int> RawGroups;
    for(int i=0;i<N;i++){
        std::uniform_int_distribution<int> dist(0, N-1-i);
        int random = dist(engine);
        RawGroups.push_back(UsableNumbers[random]);
        UsableNumbers.erase(UsableNumbers.begin()+random);
    }

    //Strings vector with a very decent feature
    std::vector<std::string> Strings = {"st","nd","th"};

    //"Final Verdict"(ZiCi,YiChUiDingYin)
    for(int i=0;i<n;i++){
        int str_i = i;
        if(str_i>2) str_i=2;
        printf("The %d%s Group:",i+1,Strings[str_i].c_str());
        for(int j=5*i;j<5*i+4;j++){
            if(RawGroups[j]<10) printf("%d  ",RawGroups[j]);
            else printf("%d ",RawGroups[j]);
        }
        printf("%d\n",RawGroups[5*i+4]);
    }
}