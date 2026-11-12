#include <iostream>


void forward_step (unsigned arr[ ] , unsigned const begin_idx , unsigned const end_idx ){
    bool sort = false;
    while(!sort){
        sort = true;
        for(unsigned i = begin_idx; i < end_idx; i++){
            if(arr[i] > arr[i+1]){
                auto t = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = t;
                sort = false;
            }
        }
    }
}


void backward_step (unsigned arr[ ], unsigned const begin_idx , unsigned const end_idx ){
    bool sort = false;
    while(!sort){
        sort = true;
        for(unsigned i = end_idx; i > begin_idx; i--){
            if(arr[i] < arr[i-1]){
                auto t = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = t;
                sort = false;
            }
        }
    }
}


void shaker_sort (unsigned arr[ ], unsigned const begin_idx , unsigned const end_idx ){
    unsigned left = begin_idx;
    unsigned right = end_idx;
    
    while (left < right) {
        forward_step(arr, left, right);
        right--;
        
        if (left < right){
            backward_step(arr, left, right);
            left++;
        }
    }
}

int main() {
    unsigned N;
    std::cin >> N;
    
    unsigned l[2000];
    

    for (int i = 0; i < N; i++) {
        std::cin >> l[i];
    }
    
    shaker_sort(l, 0, N-1);
    
    unsigned max_p = 0;

    for (int i = N -3; i > 0; i--) {
        if (l[i+2] < l[i + 1] + l[i]) {
            max_p = l[i] + l[i + 1] + l[i + 2];
            break;
        }
    }
    
    std::cout << max_p;
    
    return 0;
}