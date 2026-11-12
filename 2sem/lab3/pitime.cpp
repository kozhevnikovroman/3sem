#include <iostream>
#include <chrono>

void to2(int64_t number){
    for(int i = 31; i >= 0; i--){
        int64_t mask = 1 << i;
        if(number & mask){
            std::cout << '1';
        } else{
            std::cout << '0';
        }
        if(i==23||i==31){std::cout << ' ';}
    }
    std::cout << std::endl;
}

int main(){
    int64_t a = 100, b = -1;
    to2(a);
    to2(b);
}
