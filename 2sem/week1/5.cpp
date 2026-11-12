#include <iostream>

int main(){
    int a, b;
    int d;
    
    std::cin >> a >> b;
    d = a * b;
    int r1 = a;
    while (r1 != 0)
    {
        r1 = a % b;
        a = b;
        b = r1;
        
    }
    r1 = d / a;
    std::cout << r1 << std::endl;
}