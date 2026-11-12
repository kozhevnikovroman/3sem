#include <iostream>
#include <chrono>

//ststic_assert(sizeof(unsigned/uint32_t))==sizeof(float)

struct ArrInfo {
    int* data;
    unsigned size;      
    unsigned mem; 
};

void plus1(ArrInfo &a, int value) {
    unsigned new_mem = a.size + 1;
    int* new_data = new int[new_mem];
    
    for (unsigned i = 0; i < a.size; i++) {
        new_data[i] = a.data[i];
    }
    

    new_data[a.size] = value;
    
    delete[] a.data;
    a.data = new_data;
    a.size = new_mem;
    a.mem = new_mem;
}

void plus100(ArrInfo &a, int value) {
    if (a.size >= a.mem){
        unsigned new_mem = a.mem + 100;
        int* new_data = new int[new_mem];
        for (unsigned i = 0; i < a.size; i++) {
            new_data[i] = a.data[i];
        }
        delete[] a.data;
        a.data = new_data;
        a.mem = new_mem;
    }
    a.data[a.size] = value;
    a.size++;
}
    
    
void x2(ArrInfo &a, int value) {
    
    if (a.size >= a.mem){
        unsigned new_mem = (a.mem == 0) ? 1 : a.mem * 2;
        int* new_data = new int[new_mem];
        for (unsigned i = 0; i < a.size; i++) {
            new_data[i] = a.data[i];
        }
        
        delete[] a.data;
        a.data = new_data;
        a.mem = new_mem;
    }
    a.data[a.size] = value;
    a.size++;
}

void test(int it) {

    
    ArrInfo b1 = {nullptr, 0, 0};
    auto start = std::chrono::high_resolution_clock::now();
    for(int i = 0; i < it; i++) plus1(b1, i);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;
    std::cout << diff.count()<<',';
    delete[] b1.data;

    
    ArrInfo b2 = {nullptr, 0, 0};
    start = std::chrono::high_resolution_clock::now();
    //for(int i = 0; i < it; i++) plus100(b2, i);
    end = std::chrono::high_resolution_clock::now();
    diff = end - start;
    //std::cout << diff.count()<<',';
    delete[] b2.data;

    
    ArrInfo b3 = {nullptr, 0, 0};
    start = std::chrono::high_resolution_clock::now();
    //for(int i = 0; i < it; i++) x2(b3, i);
    end = std::chrono::high_resolution_clock::now();
    diff = end - start;
    //std::cout << diff.count()<<',';
    delete[] b3.data;
    
}
int main(){
    for(int i = 0; i < 8000; i++){
        test(i);
    }
    return 0;
}
