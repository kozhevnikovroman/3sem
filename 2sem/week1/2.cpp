#include <iostream>
#include <cmath>

int main(){
    double a, b, c;
    std::cin >> a >> b >> c;
    double d = b*b - 4*a*c;
    double d1, d2;
    if (a != 0){
        if (d > 0){
            d1 = (-b+sqrt(d))/a/2;
            d2 = (-b-sqrt(d))/a/2;
            std::cout << d2 <<" "<< d1 << std::endl;
        }
        if (d == 0){
            d1 = (-b+sqrt(d))/a/2;
            d2 = (-b-sqrt(d))/a/2;
            std::cout << d1 << std::endl;
        }
        if (d < 0){
            std::cout <<""<< std::endl;
        }
    }
    else{
        if(b != 0){
            d1 = -c/b;
            std::cout <<d1<<std::endl;
        }
        else{
            std::cout <<""<< std::endl;
        }
    }
}