#include<stdio.h>
#include<random>
#include<chrono>

int main(void){
    //Initiate random number generator
    std::vector<std::vector<int>> Group_list;
    unsigned seed = static_cast<unsigned>(
        std::chrono::system_clock::now().time_since_epoch().count()
    );
    std::mt19937 engine(seed);

    int Words = 0;
    printf("How many english words do u know?(Integer)");
    scanf("%d",&Words);
    printf("Then I guess these words as follows:\n");
    for(int i=0;i<Words;i++){
        std::uniform_int_distribution<int> dist2(2, 11);
        int randomLength = dist2(engine);
        printf("%d",i+1);
        if(i>9)printf("  ");
        if(i>99)printf(" ");
        if(i>9999){
            printf("No u are definitely lying.");
            break;
        }
        for(int j=0;j<randomLength;j++){
            std::uniform_int_distribution<int> dist(0, 25);
            char randomLetter = 'a' + dist(engine);
            printf("%c",randomLetter);
        }
        printf("\n");
        
    }
    printf("Then use these words to pass CET-4 if you can.You idiot.");
    return 0;
}