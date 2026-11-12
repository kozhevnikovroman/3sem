#include <iostream>
#include <cmath>

int main(){
    int a, f = 1;
    std::cin >> a;
    while (a != 0)
    {
        f *= a;
        a -= 1;
    }
    
    std::cout << f << std::endl;
}