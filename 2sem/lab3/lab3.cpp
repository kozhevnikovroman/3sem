#include <iostream>
#include <chrono>

void to2(uint32_t number){
    for(int i = 31; i >= 0; i--){
        uint32_t mask = 1 << i;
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
    std::cout << std::fixed; 
    std::cout.precision(2);


    /*union FloatUint{
        float f;
        uint32_t u;
    };


    FloatUint num;
    num.f = 1.0f;
    

    for (int i = 0; i <= 20; i++) {
        std::cout << num.f<<"\t";
        to2(num.u);
        
        num.f *= 10.0f;
    }*/


    float x = 1.0f;
    while (true)
    {
        float old_x = x;
        x += 1.0f;
        if(old_x == x){
            std::cout << "break"<<std::endl;
            std::cout<<x<<std::endl;
            break;
        }
        
    }


    return 0;
}