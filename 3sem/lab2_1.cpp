#include <iostream>
#include <cassert>

template <typename T, unsigned N>
class Grid final{

public:
    using value_type = T;
    using size_type = unsigned;
    
    Grid(){
        data = nullptr;
        size_last = 0;
    }
    
    template <typename... Args>
    Grid(T const &t, size_type last_size, Args ... args):
    size_last(last_size), data(new Grid<T, N - 1> [last_size]){
        for(size_type i = 0; i < size_last; i++)
        data[i] = Grid<T, N - 1>(t, args...);
    }

    Grid(const Grid<T, N>& other):
    size_last(other.size_last), data(new Grid<T, N - 1>[other.size_last]){
        for(size_type i = 0; i < size_last; i++)
        data[i] = other.data[i];
    }

    Grid(Grid<T, N>&& other):
    size_last(other.size_last), data(other.data){
        other.data = nullptr;
        other.size_last = 0;
    }

    ~Grid(){
        delete[] data;
    }

    Grid<T, N>& operator=(const Grid<T, N>& other){
        if (this == &other){return *this;}
        size_last = other.size_last;
        delete[] data;
        data = new Grid<T, N - 1>[other.size_last];
        for(size_type i = 0; i < size_last; i++)
        data[i] = other.data[i];
        return *this;
    }

    Grid<T, N>& operator=(Grid<T, N>&& other){
        if (this == &other){return *this;}
        delete[] data;
        size_last = other.size_last;
        data = other.data;
        other.data = nullptr;
        other.size_last = 0;
        return *this;
    }


    template <typename... Args>
    const T& operator()(size_type last_id, Args ... args) const{
        return data[last_id](args...);
    }

    template <typename... Args>
    T& operator()(size_type last_id, Args ... args){
        return data[last_id](args...);
    }

    const Grid<T, N - 1>& operator[](size_type last_id) const{
        return data[last_id];
    }

    Grid<T, N - 1>& operator[](size_type last_id){
        return data[last_id];
    }




private:
    Grid <T, N - 1> * data;
    size_type size_last;

};




template <typename T>
class Grid<T, 1> final{

public:
    using value_type = T;
    using size_type = unsigned;
    
    Grid(){
        data = nullptr;
        size_last = 0;
    }
    Grid(T const &t, size_type last_size):
    size_last(last_size), data(new T[last_size]){
        for(size_type i = 0; i < size_last; i++)
        data[i] = t;
    }

    Grid(const Grid<T, 1>& other):
    size_last(other.size_last), data(new T[other.size_last]){
        for(size_type i = 0; i < size_last; i++)
        data[i] = other.data[i];
    }

    Grid(Grid<T, 1>&& other):
    size_last(other.size_last), data(other.data){
        other.data = nullptr;
        other.size_last = 0;
    }

    ~Grid(){
        delete[] data;
    }

    Grid<T, 1>& operator=(const Grid<T, 1>& other){
        if (this == &other){return *this;}
        size_last = other.size_last;
        delete[] data;
        data = new T[other.size_last];
        for(size_type i = 0; i < size_last; i++)
        data[i] = other.data[i];
        return *this;
    }

    Grid<T, 1>& operator=(Grid<T, 1>&& other){
        delete[] data;
        size_last = other.size_last;
        data = other.data;
        other.data = nullptr;
        other.size_last = 0;
        return *this;
    }



    const T& operator()(size_type last_id) const{
        return data[last_id];
    }

    T& operator()(size_type last_id){
        return data[last_id];
    }

    const T& operator[] (size_type last_id) const{
        return data[last_id];
    }

    T& operator[] (size_type last_id){
        return data[last_id];
    }




private:
    T * data;
    size_type size_last;

};

template <typename T>
void swap(T& a, T& b){
    T c = std::move(a); 
    a = std::move(b);
    b = std::move(c);
}

int main(){
    int a = 1, b = 2;
    swap(a,b);
    std::cout<<a<<" "<<b;
    Grid<float,3> const g3(1.0f, 2, 3, 4);
    assert(1.0f == g3(1, 1, 1));
    Grid<float,2> g2(2.0f, 2, 5);
    assert(2.0f == g2(1, 1));
    g2 = g3[1];
    assert(1.0f == g2(1, 1));
    return 0;
}
