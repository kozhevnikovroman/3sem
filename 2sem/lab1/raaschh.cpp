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

void forward_step (unsigned arr[ ] , unsigned const begin_idx , unsigned const end_idx,  unsigned const step){
    bool sort = false;
    while(!sort){
        sort = true;
        for(unsigned i = begin_idx; i < end_idx; i+=step){
            if(arr[i] > arr[i+step]){
                auto t = arr[i];
                arr[i] = arr[i+step];
                arr[i+step] = t;
                sort = false;
            }
        }
    }
}