#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <random>
#include <unordered_set>
#include <utility>
#include <vector>

template <typename T, typename Compare = std::less<T>>
class SkipList {
private:
    static const int MAX_LEVEL = 32;

    struct Node {       // Узелочек
        T value;
        int level;
        Node** next;
        Node** prev;

        Node(int lvl) : value(), level(lvl) {
            next = new Node*[lvl]();
            prev = new Node*[lvl]();
        }

        Node(const T& val, int lvl) : value(val), level(lvl) {
            next = new Node*[lvl]();
            prev = new Node*[lvl]();
        }

        ~Node() {
            delete[] next;
            delete[] prev;
        }
    };

    Node* head;
    Node* tail;
    int cur_level;
    int elem_count;
    Compare comp;
    double prob;
    std::mt19937 rng;

    static unsigned int make_seed() {       // сид
        static unsigned int counter = 1;
        auto now = std::chrono::steady_clock::now().time_since_epoch().count();
        return static_cast<unsigned int>(now) ^ (counter++ * 2654435761u);
    }

    void init() {                 // Инициализация пустого списка
        head = new Node(MAX_LEVEL);
        tail = new Node(MAX_LEVEL);
        for (int i = 0; i < MAX_LEVEL; i++) {
            head->next[i] = tail;
            tail->prev[i] = head;
        }
        cur_level = 1;
        elem_count = 0;
    }

    int random_level() {        // Генерация случайного уровня для нового узла
        int lvl = 1;
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        while (lvl < MAX_LEVEL && lvl <= cur_level && dist(rng) < prob) {
            lvl++;
        }
        return lvl;
    }

public:
    class iterator {
    private:
        Node* node;
        friend class SkipList;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        iterator() : node(nullptr) {}
        iterator(Node* n) : node(n) {}

        reference operator*() const { return node->value; }
        pointer operator->() const { return &node->value; }

        iterator& operator++() {        
            node = node->next[0];
            return *this;
        }

        iterator operator++(int) {       
            iterator old = *this;
            node = node->next[0];
            return old;
        }

        iterator& operator--() {
            node = node->prev[0];
            return *this;
        }

        iterator operator--(int) {
            iterator old = *this;
            node = node->prev[0];
            return old;
        }

        bool operator==(const iterator& other) const { return node == other.node; }
        bool operator!=(const iterator& other) const { return node != other.node; }
    };

    using reverse_iterator = std::reverse_iterator<iterator>;

    SkipList(Compare c = Compare(), double p = 0.5)     // Конструктор по умолчанию
        : comp(c), prob(p), rng(make_seed()) {
        init();
    }

    template <typename Iter>
    SkipList(Iter first, Iter last, Compare c = Compare(), double p = 0.5)      // Конструктор из диапазона
        : comp(c), prob(p), rng(make_seed()) {
        init();
        insert(first, last);
    }

    SkipList(const SkipList& other)             // Конструктор копирования
        : comp(other.comp), prob(other.prob), rng(make_seed()) {
        init();
        insert(other.begin(), other.end());
    }
    SkipList(SkipList&& other)     // Конструктор перемещения
        : head(other.head),
          tail(other.tail),
          cur_level(other.cur_level),
          elem_count(other.elem_count),
          comp(std::move(other.comp)),
          prob(other.prob),
          rng(other.rng) {
        other.head = nullptr;
        other.tail = nullptr;
        other.cur_level = 0;
        other.elem_count = 0;
    }

    ~SkipList() {
        clear();
        delete head;
        delete tail;
    }

    SkipList& operator=(const SkipList& other) {            // оператор присваивания копированием
        if (this == &other) {
            return *this;
        }
        if (head == nullptr) {
            init();
        } else {
            clear();
        }
        comp = other.comp;
        prob = other.prob;
        insert(other.begin(), other.end());
        return *this;
    }

    SkipList& operator=(SkipList&& other)  {        // оператор присваивания перемещением
        if (this == &other) {
            return *this;
        }
        clear();
        delete head;
        delete tail;

        head = other.head;
        tail = other.tail;
        cur_level = other.cur_level;
        elem_count = other.elem_count;
        comp = std::move(other.comp);
        prob = other.prob;
        rng = other.rng;

        other.head = nullptr;
        other.tail = nullptr;
        other.cur_level = 0;
        other.elem_count = 0;
        return *this;
    }

    void set_prob(double p) { prob = p; }     

    bool empty() const { return elem_count == 0; }
    int size() const { return elem_count; }

    iterator begin() const {
        if (head == nullptr) return iterator(nullptr);
        return iterator(head->next[0]);
    }

    iterator end() const { return iterator(tail); }
    reverse_iterator rbegin() const { return reverse_iterator(end()); }
    reverse_iterator rend() const { return reverse_iterator(begin()); }

    iterator insert(const T& value) {           // Вставка одного элемента
        if (head == nullptr) {
            init();
        }

        Node* update[MAX_LEVEL];
        Node* cur = head;

        for (int i = cur_level - 1; i >= 0; i--) {
            while (cur->next[i] != tail && comp(cur->next[i]->value, value)) {
                cur = cur->next[i];
            }
            update[i] = cur;
        }

        int new_lvl = random_level();
        if (new_lvl > cur_level) {
            for (int i = cur_level; i < new_lvl; i++) {
                update[i] = head;
            }
            cur_level = new_lvl;
        }

        Node* new_node = new Node(value, new_lvl);      // Создание нового узла с уровнем new_lvl
        for (int i = 0; i < new_lvl; i++) {
            Node* before = update[i];
            Node* after = before->next[i];

            new_node->prev[i] = before;
            new_node->next[i] = after;
            before->next[i] = new_node;
            after->prev[i] = new_node;
        }

        elem_count++;
        return iterator(new_node);
    }

    template <typename Iter>
    void insert(Iter first, Iter last) {
        for (; first != last; ++first) {
            insert(*first);
        }
    }

    iterator lower_bound(const T& value) const {        // первый элемент, не меньший value
        if (head == nullptr) return end();

        Node* cur = head;
        for (int i = cur_level - 1; i >= 0; i--) {
            while (cur->next[i] != tail && comp(cur->next[i]->value, value)) {
                cur = cur->next[i];
            }
        }
        return iterator(cur->next[0]);
    }

    iterator upper_bound(const T& value) const {        // первый элемент, больший value
        if (head == nullptr) return end();

        Node* cur = head;
        for (int i = cur_level - 1; i >= 0; i--) {
            while (cur->next[i] != tail && !comp(value, cur->next[i]->value)) {
                cur = cur->next[i];
            }
        }
        return iterator(cur->next[0]);
    }
    iterator find(const T& value) const {       // элемент, равный value
        iterator it = lower_bound(value);
        if (it != end() && !comp(value, *it)) {
            return it;
        }
        return end();
    }

    int count(const T& value) const {       // Подсчёт количества элементов, равных value
        int res = 0;
        iterator it = lower_bound(value);
        while (it != end() && !comp(value, *it)) {
            res++;
            ++it;
        }
        return res;
    }

    std::pair<iterator, iterator> equal_range(const T& value) const {       // диапазон элементов, равных value
        return {lower_bound(value), upper_bound(value)};
    }

    void clear() {                 
        if (head == nullptr) return;

        Node* cur = head->next[0];
        while (cur != tail) {
            Node* next_node = cur->next[0];
            delete cur;
            cur = next_node;
        }

        for (int i = 0; i < MAX_LEVEL; i++) {
            head->next[i] = tail;
            tail->prev[i] = head;
        }
        cur_level = 1;
        elem_count = 0;
    }

    iterator erase(iterator pos) {                      // Удаление элемента по итератору
        if (head == nullptr || pos == end() || pos.node == nullptr) {
            return end();
        }

        Node* target = pos.node;
        Node* next_node = target->next[0];

        for (int i = 0; i < target->level; i++) {
            Node* before = target->prev[i];
            Node* after = target->next[i];
            before->next[i] = after;
            after->prev[i] = before;
        }

        delete target;
        elem_count--;

        while (cur_level > 1 && head->next[cur_level - 1] == tail) {
            cur_level--;
        }

        return iterator(next_node);
    }

    iterator erase(iterator first, iterator last) {             // Удаление диапазона элементов
        while (first != last) {
            first = erase(first);
        }
        return last;
    }


    int count_find_steps(const T& value) const {            // Подсчёт количества шагов поиска элемента value
        if (head == nullptr) return 0;
        int steps = 0;
        Node* cur = head;
        for (int i = cur_level - 1; i >= 0; i--) {
            steps++;
            while (cur->next[i] != tail && comp(cur->next[i]->value, value)) {
                cur = cur->next[i];
                steps++;
            }
        }
        return steps;
    }
};

double get_median(std::vector<double> vals) {       
    std::sort(vals.begin(), vals.end());
    return vals[vals.size() / 2];
}

void warmup() {                                 // Разогрев процессора
    std::mt19937 gen(42);
    SkipList<int> sl;
    for (int i = 0; i < 15000; i++) {
        sl.insert(gen());
    }
    volatile int dummy = 0;
    for (int i = 0; i < 10000; i++) {
        if (sl.find(gen()) != sl.end()) dummy++;
    }
}

// Эксперимент 1: 50 точек от N = 500 до N = 100 000
void test_complexity() {
    std::ofstream out("complexity.csv");
    out << "N,insert_ns,find_ns,erase_ns,find_steps\n";

    std::mt19937 gen(12345);
    std::uniform_int_distribution<int> val_dist(0, 1000000000);

    const int NUM_POINTS = 50;
    const double N_MIN = 500.0;
    const double N_MAX = 100000.0;

    std::vector<int> sizes;
    for (int i = 0; i < NUM_POINTS; i++) {
        double frac = static_cast<double>(i) / (NUM_POINTS - 1);
        int n = static_cast<int>(std::round(N_MIN * std::pow(N_MAX / N_MIN, frac)));
        sizes.push_back(n);
    }

    volatile int sink = 0; // защита от вырезания кода оптимизатором

    for (int idx = 0; idx < NUM_POINTS; idx++) {
        int n = sizes[idx];
        SkipList<int> sl;
        std::vector<int> data(n);
        for (int i = 0; i < n; i++) {
            data[i] = val_dist(gen);
            sl.insert(data[i]);
        }

        // --- 1. Поиск (7 прогонов по 5000 запросов -> медиана) ---
        const int FIND_Q = 5000;
        const int FIND_TRIALS = 7;
        std::vector<double> find_times;
        long long total_steps = 0;
        for (int t = 0; t < FIND_TRIALS; t++) {
            std::vector<int> queries(FIND_Q);
            for (int i = 0; i < FIND_Q; i++) {
                queries[i] = data[gen() % n];
            }

            auto t1 = std::chrono::steady_clock::now();
            for (int x : queries) {
                if (sl.find(x) != sl.end()) {
                    sink++;
                }
            }
            auto t2 = std::chrono::steady_clock::now();
            double ns = std::chrono::duration<double, std::nano>(t2 - t1).count() / FIND_Q;
            find_times.push_back(ns);

            if (t == 0) {
                for (int x : queries) {
                    total_steps += sl.count_find_steps(x);
                }
            }
        }

        double find_ns = get_median(find_times);
        double avg_steps = static_cast<double>(total_steps) / FIND_Q;

        // --- 2. Вставка и удаление (размер N остаётся постоянным!) ---
        int batch = std::max(50, std::min(500, n / 10));
        int rounds = std::max(5, 2500 / batch);
        const int IE_TRIALS = 5;

        std::vector<double> insert_times;
        std::vector<double> erase_times;

        for (int t = 0; t < IE_TRIALS; t++) {
            double ins_total = 0.0;
            double er_total = 0.0;

            for (int r = 0; r < rounds; r++) {
                std::vector<int> extra(batch);
                for (int i = 0; i < batch; i++) {
                    extra[i] = val_dist(gen);
                }

                auto t1 = std::chrono::steady_clock::now();
                for (int x : extra) {
                    sl.insert(x);
                }
                auto t2 = std::chrono::steady_clock::now();
                ins_total += std::chrono::duration<double, std::nano>(t2 - t1).count();

                auto t3 = std::chrono::steady_clock::now();
                for (int x : extra) {
                    auto it = sl.find(x);
                    if (it != sl.end()) {
                        sl.erase(it);
                    }
                }
                auto t4 = std::chrono::steady_clock::now();
                er_total += std::chrono::duration<double, std::nano>(t4 - t3).count();
            }

            int total_ops = rounds * batch;
            insert_times.push_back(ins_total / total_ops);
            erase_times.push_back(er_total / total_ops);
        }

        double insert_ns = get_median(insert_times);
        double erase_ns = get_median(erase_times);

        out << n << "," << insert_ns << "," << find_ns << "," << erase_ns << "," << avg_steps << "\n";
        std::cout << "[" << std::setw(2) << (idx + 1) << "/" << NUM_POINTS << "] "
                  << "N=" << std::setw(6) << n
                  << " | ins=" << std::fixed << std::setprecision(1) << insert_ns << " ns"
                  << " | find=" << find_ns << " ns"
                  << " | erase=" << erase_ns << " ns"
                  << " | steps=" << avg_steps << "\n";
    }

    out.close();
    std::cout << "Saved complexity.csv\n\n";
}

// Эксперимент 2: 76 точек вероятности p от 0.05 до 0.80 с шагом 0.01
void test_probability() {
    std::ofstream out("prob.csv");
    out << "p,find_ns,find_steps,N\n";

    std::mt19937 gen(54321);
    std::uniform_int_distribution<int> val_dist(0, 1000000000);

    const int N = 15000;
    const int FIND_Q = 5000;
    const int BUILDS = 3; // строим 3 независимых списка для сглаживания рандома
    const int TRIALS = 5; // 5 замеров на каждый список -> медиана

    std::vector<int> data(N);
    for (int i = 0; i < N; i++) {
        data[i] = val_dist(gen);
    }
    std::vector<int> queries(FIND_Q);
    for (int i = 0; i < FIND_Q; i++) {
        queries[i] = data[gen() % N];
    }

    volatile int sink = 0;

    for (int k = 5; k <= 80; k++) {
        double p = k / 100.0;
        double sum_ns = 0.0;
        double sum_steps = 0.0;

        for (int b = 0; b < BUILDS; b++) {
            SkipList<int> sl;
            sl.set_prob(p);
            for (int x : data) {
                sl.insert(x);
            }
            std::vector<double> times;
            for (int t = 0; t < TRIALS; t++) {
                auto t1 = std::chrono::steady_clock::now();
                for (int x : queries) {
                    if (sl.find(x) != sl.end()) {
                        sink++;
                    }
                }
                auto t2 = std::chrono::steady_clock::now();
                double ns = std::chrono::duration<double, std::nano>(t2 - t1).count() / FIND_Q;
                times.push_back(ns);
            }
            sum_ns += get_median(times);

            long long st = 0;
            for (int x : queries) {
                st += sl.count_find_steps(x);
            }
            sum_steps += static_cast<double>(st) / FIND_Q;
        }

        double avg_ns = sum_ns / BUILDS;
        double avg_steps = sum_steps / BUILDS;

        out << std::fixed << std::setprecision(2) << p << ","
            << std::setprecision(2) << avg_ns << ","
            << avg_steps << "," << N << "\n";

        if (k % 5 == 0) {
            std::cout << "p=" << std::fixed << std::setprecision(2) << p
                      << " | find=" << std::setprecision(1) << avg_ns << " ns"
                      << " | steps=" << avg_steps << "\n";
        }
    }

    out.close();
    std::cout << "Saved prob.csv\n";
}

int main() {
    SkipList<int> sl;
    assert(sl.empty() && sl.size() == 0);

    sl.insert(5);
    sl.insert(1);
    sl.insert(5);
    sl.insert(3);
    sl.insert(5);
    sl.insert(8);

    assert(!sl.empty() && sl.size() == 6);
    assert(sl.count(5) == 3 && sl.count(2) == 0);

    auto it5 = sl.find(5);
    assert(it5 != sl.end() && *it5 == 5);
    assert(sl.find(99) == sl.end());

    auto before5 = it5;
    --before5;
    assert(*before5 == 3);

    assert(*sl.lower_bound(4) == 5);
    assert(*sl.upper_bound(5) == 8);

    auto range = sl.equal_range(5);
    assert(std::distance(range.first, range.second) == 3);
    assert(std::is_sorted(sl.begin(), sl.end()));

    std::vector<int> rev(sl.rbegin(), sl.rend());
    assert(rev.size() == 6 && rev[0] == 8 && rev[5] == 1);

    auto it8 = sl.find(8);
    sl.erase(it5);
    assert(sl.size() == 5 && sl.count(5) == 2 && *it8 == 8);

    auto range2 = sl.equal_range(5);
    sl.erase(range2.first, range2.second);
    assert(sl.size() == 3 && sl.count(5) == 0 && *it8 == 8);

    std::unordered_set<int> us = {10, 2, 7, 4};
    SkipList<int> from_set(us.begin(), us.end());
    assert(from_set.size() == 4 && *from_set.begin() == 2);
    from_set.insert(us.begin(), us.end());
    assert(from_set.size() == 8 && from_set.count(7) == 2);

    SkipList<int> copy_sl(sl);
    SkipList<int> assign_sl;
    assign_sl = copy_sl;
    SkipList<int> moved_sl(std::move(copy_sl));
    SkipList<int> move_assign_sl;
    move_assign_sl = std::move(moved_sl);
    assert(move_assign_sl.size() == 3 && copy_sl.empty() && moved_sl.empty());

    SkipList<int, std::greater<int>> desc;
    desc.insert(1);
    desc.insert(5);
    desc.insert(3);
    assert(*desc.begin() == 5);
    assert(std::is_sorted(desc.begin(), desc.end(), std::greater<int>()));

    sl.clear();
    assert(sl.empty() && sl.begin() == sl.end());

    std::cout << "All assert tests passed!\n\n";

    warmup();
    test_complexity();
    test_probability();

    return 0;
}