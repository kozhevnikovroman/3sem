#include <iostream>


long long downfib(int n, int memo[]) {
        
        if (n <= 1) {
            memo[n] = n;
            return n;
        }
        
        
        if (memo[n] != -1) {
            return memo[n];
        }
        
        memo[n] = downfib(n - 1,memo) + downfib(n - 2,memo);
        return memo[n];
    }

long long fib(int n) {
        if (n < 0) return -1;
        if (n <= 1) return n;
        
        
        long long dp[100];
        

        dp[0] = 0;
        dp[1] = 1;
        
        
        for (int i = 2; i <= n; i++) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }
        
        return dp[n];
    }




int main(){
    int memo[100];
    for(int i = 0; i < 100; i++) {memo[i]=-1;}
    //....
}
