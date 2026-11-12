#include <iostream>
#include <cmath>
#include <random>

unsigned *generate_array(int N, std::default_random_engine& rng) {
    // State of random generator is changed due to forwarding by reference (&)
    std::uniform_int_distribution<unsigned> dstr(0, 999);
    unsigned *ptr = new unsigned[N];
    for (int idx = 0; idx < N; ++idx) {
        ptr[idx] = dstr(rng);
    }
    return ptr;
}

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
    unsigned seed = 0;
    std::default_random_engine rng(seed);
    unsigned *forward = generate_array(100, rng);
    unsigned *backward = generate_array(100, rng);
    unsigned *shaker = generate_array(100, rng);

    forward_step(forward, 0, 99);
    backward_step(backward, 0, 99);
    shaker_sort(shaker, 0, 99);

    for(int i = 0; i < 100; i ++){
        std::cout<<forward[i]<<' ';
    }
    std::cout<<std::endl;

    for(int i = 0; i < 100; i ++){
        std::cout<<backward[i]<<' ';
    }
    std::cout<<std::endl;

    for(int i = 0; i < 100; i ++){
        std::cout<<shaker[i]<<' ';
    }
    std::cout<<std::endl;
}