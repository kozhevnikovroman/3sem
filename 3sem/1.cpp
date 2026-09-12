#include <iostream>
#include <cmath>


int main(){
    int N;
    std::cin >> N;
    int j = 1;
    int ai;
    int a[10000];
    int ch=0, nch =0;
    for(int i = 0; i < N; i++){
        std::cin>>ai;
        a[i] = ai%2;
    }
    while (j < N)
    {
        for(int i = 0; i < j; i++){
            ch+=1-a[i];
        }
        for(int i = j; i < N; i++){
            nch+=a[i];
        }
        if(nch ==ch){
            break;
        }
        j+=1;
        ch=0;
        nch = 0;
    }
    std::cout<<j;
}