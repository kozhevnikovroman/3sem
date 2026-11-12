#include <iostream>
#include <cmath>

//Ряд Мадхавы (ряд Грегори — Лейбница
float leibn(int n){
    float term = 4.0f / (2.0f * n + 1.0f);
    if(n % 2 == 0){return term;} else{return -term;} 
}

//формула виета
float viet(int n) {
    if (n == 1) {
        return sqrt(2.0f); 
    }
    return sqrt(2.0f + viet(n-1));
}
//метод архимеда
float arh(float sn){
    return sqrt(2.0f-sqrt(4.0f-sn*sn));
}

//ряд нилаканта
float nil(int n){
    float term = 4.0f / ((2*n)* (2*n+1) * (2*n+2));
    if(n % 2 == 0){return -term;} else{return +term;} 
}

//Формула Валлиса
float val(int n){
    return (4.0f*n*n)/(4.0f*n*n - 1.0f);   
}

int main() {
    std::cout << std::fixed;
    std::cout.precision(8);
    
    /*unsigned n = 1; 
    float pi = 1.0f;
    
    while (n < 30) { 
        pi = pi * 2.0f / viet(n);
        std::cout << pi * 2.0f << ',' << ' '; 
        n++;
    }*/

    /*unsigned n = 0; 
    float pi = 0.0f;
    
    while (n < 100000) { 
        pi = pi + leibn(n);
        if(n%20==0){std::cout << pi << ',' << ' '; }
        n++;
    }*/
    
    
    
    /*unsigned n = 4; 
    float sn = sqrt(2.0f);
    
    while (n < 1000000) { 
        sn = arh(sn);
        std::cout << sn*n << ',' << ' ';
        n*=2;
    }*/


    /*
    unsigned n = 1; 
    float pi = 3.0f;
    while (n < 1000) { 
        pi = pi + nil(n);
        if(n%1==0){std::cout << pi << ',' << ' '; }
        n++;
    }
    */
    
    unsigned n = 1; 
    float pi = 1.0f;
    while (n <= 30) { 
        pi = pi * val(n);
        std::cout << pi*2 << ',' << ' '; 
        n++;
    }


    return 0;
}