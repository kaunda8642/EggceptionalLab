// EggceptionalLab.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <exception>

// ------------------- Egg Base Class -------------------
class Egg {
protected:
    std::string size;
    std::string flavor;

public:
    Egg(std::string sz, std::string fl) : size(sz), flavor(fl) {}
    virtual ~Egg() {}

    std::string get_size() const { return size; }
    std::string get_flavor() const { return flavor; }

    virtual void eat_egg() const = 0; // pure virtual
};

// ------------------- BadEgg Exception -------------------
class BadEgg : public std::exception {
public:
    const char* what() const noexcept override {
        return "Yuck! That egg was rotten!";
    }
};

// ------------------- Concrete Eggs -------------------
class BoiledEgg : public Egg {
public:
    BoiledEgg() : Egg("Medium", "Savory") {}
    void eat_egg() const override {
        std::cout << "You eat the boiled egg. It's firm and " << flavor << ".\n";
    }
};

class ScrambledEgg : public Egg {
public:
    ScrambledEgg() : Egg("Large", "Buttery") {}
    void eat_egg() const override {
        std::cout << "You eat the scrambled egg. It's fluffy and " << flavor << ".\n";
    }
};

class RottenEgg : public Egg {
public:
    RottenEgg() : Egg("Small", "Putrid") {}
    void eat_egg() const override {
        throw BadEgg();
    }
};

// ------------------- Carton Class -------------------
class Carton {
private:
    std::vector<std::shared_ptr<Egg>> eggs;

public:
    Carton() {
        eggs.reserve(12);
    }

    void add_egg(std::shared_ptr<Egg> egg) {
        if (eggs.size() < 12) {
            eggs.push_back(egg);
        }
        else {
            std::cout << "Carton is full!\n";
        }
    }

    void eat_next_egg() {
        if (eggs.empty()) {
            std::cout << "Carton is empty!\n";
            return;
        }

        std::shared_ptr<Egg> egg = eggs.back();
        eggs.pop_back();

        try {
            egg->eat_egg();
        }
        catch (const BadEgg& e) {
            std::cout << "Warning: " << e.what() << "\n";
        }
    }
};

int main() {
    Carton carton;

    // Add various eggs
    carton.add_egg(std::make_shared<BoiledEgg>());
    carton.add_egg(std::make_shared<ScrambledEgg>());
    carton.add_egg(std::make_shared<RottenEgg>());
    carton.add_egg(std::make_shared<BoiledEgg>());
    carton.add_egg(std::make_shared<ScrambledEgg>());

    std::cout << "Eating eggs from the carton:\n";
    for (int i = 0; i < 6; ++i) {
        carton.eat_next_egg();
    }

    return 0;
}

