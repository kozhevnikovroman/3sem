#include <iostream>
#include <algorithm>

// Глобальные константы для управления размером
std::size_t current_capacity = 4; // Начальный размер
std::size_t current_size = 0;    // Текущее кол-во элементов

// 1. Инициализация очереди
void queue_new(std::size_t &read, std::size_t &write, int* &data) {
    read = 0;
    write = 0;
    current_size = 0;
    data = new int[current_capacity];
}

// 2. Извлечение элемента (FIFO)
bool queue_poll(std::size_t &read, std::size_t &write, int* &data, int &element) {
    if (current_size == 0) return false;

    element = data[read];
    read = (read + 1) % current_capacity;
    current_size--;
    return true;
}

// Вспомогательная функция для расширения массива
bool resize(std::size_t &read, std::size_t &write, int* &data) {
    std::size_t old_capacity = current_capacity;
    std::size_t new_capacity = old_capacity * 2; // Оптимальная стратегия (x2)
    
    int* new_data = new(std::nothrow) int[new_capacity];
    if (!new_data) return false;

    // Важно: переносим элементы так, чтобы они шли подряд от 0 до current_size
    for (std::size_t i = 0; i < current_size; ++i) {
        new_data[i] = data[(read + i) % old_capacity];
    }

    delete[] data;
    data = new_data;
    read = 0;
    write = current_size;
    current_capacity = new_capacity;
    return true;
}

// 3. Добавление элемента
bool queue_push(std::size_t &read, std::size_t &write, int* &data, int element) {
    if (current_size == current_capacity) {
        if (!resize(read, write, data)) return false;
    }

    data[write] = element;
    write = (write + 1) % current_capacity;
    current_size++;
    return true;
}

// 4. Удаление очереди
void queue_del(int* &data) {
    delete[] data;
    data = nullptr;
}

int main() {
    std::size_t r, w;
    int* my_queue;
    int val;

    queue_new(r, w, my_queue);

    // Пример работы
    for(int i = 1; i <= 10; ++i) queue_push(r, w, my_queue, i * 10);
    
    while(queue_poll(r, w, my_queue, val)) {
        std::cout << val << " ";
    }

    queue_del(my_queue);
    return 0;
}