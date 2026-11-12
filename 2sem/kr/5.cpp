#include <iostream>

int main(){
    int N;
    std::cin >> N;
    int a0 = 1, a1 = 1, a2 = 2;
    int buf;
    if(N == 1) {std::cout << 1;}
    else if (N==2)
    {
        std::cout << 2;
    }
    else{
    
    for(int i = 3; i < N + 1; i++){
        buf = 2*a2 + a1;
        a0 = a1;
        a1 = a2;
        a2 = buf;
    }}
    std::cout<<a2;
}

#include <iostream>

int main() {
    int n;
    std::cin >> n;
    
    if (n == 1) {
        std::cout << 1 << "\n";
        return 0;
    }
    if (n == 2) {
        std::cout << 2 << "\n";
        return 0;
    }
    
    long long a = 1; 
    long long b = 1; 
    long long c = 2; 
    
    for (int i = 3; i <= n; i++) {
        long long next = 2 * c + a;
        a = b;
        b = c;
        c = next;
    }
    
    std::cout << c << "\n";
    return 0;
}