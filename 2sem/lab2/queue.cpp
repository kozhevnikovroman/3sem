#include <iostream>
#include <chrono>

struct Queue {
    int* data;         
    unsigned read;  
    unsigned write;  
    unsigned size; 
    unsigned count;
};

void queue_new(Queue &q) {
    q.size = 1; 
    q.read = 0;
    q.write = 0;
    q.count = 0;
    q.data = new int[q.size];
}

bool queue_resize(Queue &q) {
    unsigned new_size = q.size * 2;
    int* new_data = new int[new_size];
    

    for (unsigned i = 0; i < q.count; i++) {
        new_data[i] = q.data[(q.read + i) % q.size];
    }

    delete[] q.data;
    q.data = new_data;
    q.read = 0;
    q.write = q.count;
    q.size = new_size;
    
    return true;
}


bool queue_push(Queue &q, int element) {
    if (q.count == q.size) {
        if (!queue_resize(q)) return false;
    }

    q.data[q.write] = element;
    q.write = (q.write + 1) % q.size;
    q.count++;
    return true;
}

bool queue_pull(Queue &q, int &element) {
    if (q.count == 0) return false;

    element = q.data[q.read];
    q.read = (q.read + 1) % q.size;
    q.count--;
    return true;
}

void queue_del(Queue &q) {
    delete[] q.data;
    q.data = nullptr;
    q.count = 0;
}
{
    for(int i = 0; i < k; i++){b[i] = a[i];}
    for(int i = k + 1; i < N; i++){b[i-1] = a[i];}
}

int main() {
    Queue q;
    queue_new(q);

    
    for(int N = 0; N < 8000; N++){
    auto start = std::chrono::high_resolution_clock::now();
    for(int i = 0; i < N; i++) queue_push(q, i);
    auto end = std::chrono::high_resolution_clock::now();
    auto diff = end - start;
    //std::cout << diff.count() << ',';
    

    start = std::chrono::high_resolution_clock::now();
    for(int i = 0; i < N; i++) queue_pull(q, i);
    end = std::chrono::high_resolution_clock::now();
    diff = end - start;
    std::cout << diff.count() << ',';
    }
    delete[] q.data;


}