#include <iostream>

int main(){
    int a;
    std::cin >> a;
    bool ans = 1;
    int pr, obr;
    pr = a;
    while (a != 0){
        obr = obr * 10 + a % 10;
        a = a / 10;
    }
    if(pr != obr){
        ans = 0;
    }
    std::cout << ans << std::endl;
}