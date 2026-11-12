#include <iostream>

int main(){
    int a, b;
    std::cin >> a >> b;
    int r1 = a;
    while (r1 != 0)
    {
        r1 = a % b;
        a = b;
        b = r1;
        
    }
    
    std::cout << a << std::endl;
}