#include <iostream>
#include <cassert>

template <typename T>
class Grid final{

public:
    using value_type = T;
    using size_type = unsigned;

    Grid(T const &t):
    size_x(1), size_y(1), data(new T[1]) {
        data[0] = t;
    }

    Grid(size_type x_size, size_type y_size):
    size_x(x_size), size_y(y_size), data(new T[x_size * y_size]) {
    }

    Grid(size_type x_size, size_type y_size, T const &t):
    size_x(x_size), size_y(y_size), data(new T[x_size * y_size]){
        for(size_type i = 0; i < size_x * size_y; i++){
            data[i] = t;
        }
    }

    Grid(const Grid<T>& other):
    size_x(other.size_x), size_y(other.size_y), data(new T[other.size_x * other.size_y]){
        for(value_type i = 0; i < size_x * size_y; i++){
            data[i] = other.data[i];
        }
    }

    //перемещение
    Grid(Grid<T>&& other):
    size_x(other.size_x), size_y(other.size_y), data(other.data){
        other.data = nullptr;
        other.size_x = 0;
        other.size_y = 0;
    }

    //деструктор
    ~Grid(){
        delete[] data;
    }

    //присваивание
    Grid<T>& operator=(const Grid<T>& other){
        if (this == &other){return *this;}
        size_x = other.size_x;
        size_y = other.size_y;
        delete[] data;
        data = new T[other.size_x * other.size_y];
        for(size_type i = 0; i < size_x * size_y; i++){
            data[i] = other.data[i];
        }
        return *this;
    }


    //перемещение
    Grid<T>& operator=(Grid<T>&& other){
        if (this == &other){return *this;}
        delete[] data;
        size_x = other.size_x;
        size_y = other.size_y;
        data = other.data;
        other.data = nullptr;
        other.size_x = 0;
        other.size_y = 0;
        return *this;
    }



    const T operator()(size_type x_id, size_type y_id) const{
        return data[size_y * x_id + y_id];
    }

    T& operator()(size_type x_id, size_type y_id){
        return data[size_y * x_id + y_id];
    }

    T* operator[](size_type x_id){
        return ((data + size_y * x_id));
    }

    const T* operator[](size_type x_id) const{
        return ((data + size_y * x_id));
    }

    size_type get_x_size() const{return size_x;}
    size_type get_y_size() const{return size_y;}



private:
    T * data;
    size_type size_x, size_y;

};

struct Test {
    Test(int) {}
    Test() = delete;
};

int main(){
    int a = 3;
    Grid<int> g1(a);
    std::cout << "g1: " <<g1(0, 0) << std::endl;
    Grid<int> g2(4, 3);
    std::cout << "g2: " << g2(2, 2) << std::endl;
    Grid<int> g3(4, 6, 2);
    std::cout << "g3: " << g3(3, 5) << std::endl;
    Grid<int> g4 = g2;
    std::cout << "g4: " << g4[2][2] << std::endl;
    g4 = std::move(g1);
    //std::cout << "g4: " << g4(0, 0) << std::endl;
    //g4 = g3;
    std::cout << "g3: " << g3(3, 5) << std::endl;
    g4(2,2) = 7;
    std::cout << "g4: " << g4[2] << std::endl;

    Grid<float> g(2, 3, 0.0f);
    assert(3 == g.get_y_size());
    assert(2 == g.get_x_size());
    using gsize_t = Grid<float>::size_type;
    for (gsize_t y_idx = 0; y_idx != g.get_y_size(); ++y_idx)
    for (gsize_t x_idx = 0; x_idx != g.get_x_size(); ++x_idx)
    assert(0.0f == g[x_idx][y_idx]);
    for (gsize_t y_idx = 0; y_idx != g.get_y_size(); ++y_idx)
    for (gsize_t x_idx = 0; x_idx != g.get_x_size(); ++x_idx)
    g[x_idx][y_idx] = 1.0f;
    for (gsize_t y_idx = 0; y_idx != g.get_y_size(); ++y_idx)
    for (gsize_t x_idx = 0; x_idx != g.get_x_size(); ++x_idx)
    assert(1.0f == g(x_idx, y_idx));
    return 0;
}
