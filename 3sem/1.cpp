#include <random>
#include <iostream>

class Dice_Base{
public:
    virtual unsigned roll() = 0;

    virtual ~Dice_Base(){}
};

class Dice : public Dice_Base{
public:
    Dice(unsigned max, unsigned seed):
        max(max), dstr(1, max), reng(seed) { }
    
    unsigned roll() override{
        return dstr(reng);
    }

    virtual ~Dice(){}

private:
    unsigned max;
    std::uniform_int_distribution<unsigned> dstr;
    std::default_random_engine reng;
};

class ThreeDicePool : public Dice_Base{
public:
    ThreeDicePool(Dice_Base * ptr_1, Dice_Base * ptr_2, Dice_Base * ptr_3):
    gen_1(ptr_1), gen_2(ptr_2), gen_3(ptr_3){}
        
    unsigned roll() override {
        return gen_1 ->roll() + gen_2 ->roll() + gen_3 ->roll();
    }

    ~ThreeDicePool(){}

private:
    Dice_Base* gen_1;
    Dice_Base* gen_2;
    Dice_Base* gen_3;
};

class Peantly_Dice: virtual public Dice_Base{
public:
    Peantly_Dice(Dice_Base* ptr): gen(ptr){}

    ~Peantly_Dice(){}

    unsigned roll() override{
        return std::min(gen ->roll(), gen ->roll());
    }
private:
    Dice_Base* gen;
};

class Bonus_Dice: virtual public Dice_Base{
public:
    Bonus_Dice(Dice_Base* ptr): gen(ptr){}

    ~Bonus_Dice(){}

    unsigned roll() override{
        return std::max(gen ->roll(), gen ->roll());
    }
private:
    Dice_Base* gen;
};

double Expected_value(Dice_Base* d, unsigned number_of_rolles = 1){
    auto accum = 0llu;
    for(unsigned i = 0; i < number_of_rolles; i++){
        accum += d->roll();
    }
    return static_cast<double>(accum) / static_cast<double>(number_of_rolles);
}

double value_probability(unsigned value, Dice_Base* d, unsigned number_of_rolls = 1){
    auto amount = 0llu;
    for(unsigned i = 0; i < number_of_rolls; i++){
        if(value == d->roll()){
            amount += 1;
        }
    }
    return(static_cast<double>(amount) / static_cast<double>(number_of_rolls));
}

class Double_Dice : public Peantly_Dice, public Bonus_Dice{
public:
    Double_Dice(Dice_Base* ptr):Peantly_Dice(ptr), Bonus_Dice(ptr){}

    virtual ~Double_Dice(){}

    unsigned roll() override{
        return (Peantly_Dice::roll() + Bonus_Dice::roll());
    }
private:
};


void print_python_list(const std::string& name, unsigned min_val, unsigned max_val, Dice_Base* d, unsigned rolls) {
    std::cout << name << " = [";
    for (unsigned v = min_val; v <= max_val; ++v) {
        std::cout << value_probability(v, d, rolls);
        if (v < max_val) std::cout << ", ";
    }
    std::cout << "]\n";
}



int main(){

    const unsigned ROLLS = 100000;

    // 1. Случайная величина [1, 100] (разные seed для независимости)
    Dice d100_base(100, 101);
    Dice d100_pen_src(100, 202);
    Dice d100_bon_src(100, 303);

    Peantly_Dice d100_penalty(&d100_pen_src);
    Bonus_Dice d100_bonus(&d100_bon_src);

    print_python_list("d100_normal",  1, 100, &d100_base,    ROLLS);
    print_python_list("d100_penalty", 1, 100, &d100_penalty, ROLLS);
    print_python_list("d100_bonus",   1, 100, &d100_bonus,   ROLLS);

    std::cout << "\n";

    // 2. ThreeDicePool из трёх кубиков [1, 6] (возможные суммы от 3 до 18)
    Dice p1(6, 11), p2(6, 22), p3(6, 33);
    ThreeDicePool pool_base(&p1, &p2, &p3);

    Dice p4(6, 44), p5(6, 55), p6(6, 66);
    ThreeDicePool pool_pen_src(&p4, &p5, &p6);
    Peantly_Dice pool_penalty(&pool_pen_src);

    Dice p7(6, 77), p8(6, 88), p9(6, 99);
    ThreeDicePool pool_bon_src(&p7, &p8, &p9);
    Bonus_Dice pool_bonus(&pool_bon_src);

    print_python_list("pool_normal",  3, 18, &pool_base,    ROLLS);
    print_python_list("pool_penalty", 3, 18, &pool_penalty, ROLLS);
    print_python_list("pool_bonus",   3, 18, &pool_bonus,   ROLLS);


    // Задание 3
    Dice d100_double_src(100, 777);
    Double_Dice dd(&d100_double_src);

    std::cout << "Expected value Double_Dice: " << Expected_value(&dd, 100000) << "\n\n";

    print_python_list("dd_probs", 2, 200, &dd, 100000);
    return 0;
    /*//PART_1
    std::cout << "1" << std::endl;
    Dice * D1 = new Dice(6, 9);
    Dice * D2 = new Dice(6, 9);
    Dice D3(6, 3);
    std::cout << "Roll3: " << D3.roll() << std::endl;
    std::cout << "Roll2: " << D2 ->roll() << std::endl;
    std::cout << "Roll1: " << D1 ->roll() << std::endl;
    ThreeDicePool TD(D1, D2, &D3);
    std::cout << "T_Roll: " << TD.roll() << std::endl;//sum of D1, D2, D3 roll = roll TD| roll for the first time
    std::cout << "Exp3: " << Expected_value(&D3, 1000) << std::endl;
    std::cout << "Exp2: " << Expected_value(D2, 1000) << std::endl;
    std::cout << "Exp1: " << Expected_value(D1, 1000) << std::endl;
    std::cout << "TExp: " << Expected_value(&TD, 1000) << std::endl;
    delete D1;
    delete D2;*/

    /*//PART_2
    Dice* D1 = new Dice(100, 1);
    Dice* D2 = new Dice(100, 1);
    Peantly_Dice PD(D1);
    Bonus_Dice BD(D2);
    Dice * D_1 = new Dice(10, 14789);
    Dice * D_2 = new Dice(10, 10755);
    Dice * D_3 = new Dice(10, 191480);
    ThreeDicePool TD(D_1, D_2, D_3);
    //for(int i = 0; i < 10; i++){
    //    std::cout << "Peantly_Dice: " << PD.roll() << " " << "Bonus_Dice: "<< BD.roll() << std::endl;
    //}
    //std::cout << std::endl << "Value Probability" << std::endl;
    //for(int i = 1; i <= 6; i++){
    //    std::cout << i << "PD: " << value_probability(i, &PD, 1000) << " " << "BD: "<< value_probability(i, &BD, 1000) << std::endl;
    //}
    for(int i = 0; i < 30; i++){
        std::cout << "\n" << value_probability(i, &TD, 100000);
    }*/


    /*std::cout << "0" << std::endl;
    Dice* D = new Dice(100, 1);
    //std::cout << "1" << std::endl;
    Double_Dice DD(D);
    //std::cout << "2" << std::endl;
    std::cout << "Double Dice roll:" << DD.roll() << std::endl;
    //std::cout << "Double Dice roll:" << DD.roll() << std::endl;
    for(int i = 0; i < 200; i++){std::cout << ", " << value_probability(i, &DD, 100000);}
    return 0;*/

}
