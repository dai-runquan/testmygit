#ifndef EQUIPMENT_H  
#define EQUIPMENT_H 

#include <string>

class Equipment {
public:
	Equipment(std::string n, int atk, int def, int p, int dur = 5) : name(n), attack(atk), defense(def), price(p), durability(dur) {};
    ~Equipment() {};
	std::string getname()const { return name; }
    int getattack()const { return attack; }
    int getdefense()const { return defense; }
	int getprice()const { return price; }
    int getdurability()const { return durability; }
    void reduceDurability() { if (durability > 0) durability--; }
	bool isBroken()const { return durability <= 0; }

private:
    std::string name;
    int attack;
    int defense;
    int price;
    int durability{5};
};

#endif 