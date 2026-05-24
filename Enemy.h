#include <string>
#include <ctime>
#include <cstdlib>
#include <iostream>
#include <algorithm>
#include "Player.h"

class Enemy {
public:
	Enemy(std::string n, int hp, int atk, int gold, int exp) :name(n), health(hp), rawattack(atk), gold(gold), experience(exp) {};
	~Enemy() {};
	bool isalive() const {
		return health > 0;
	}
	void attack(Player* player) const {
		std::cout << name << " attacks you for " << rawattack << " damage!" << std::endl;
		player->takedamage(rawattack);
	}
	void takedamage(int damage) {
		health -= damage;
		if (health > 0) {
			std::cout << name << " takes " << damage << " damage! Remaining health: " << health << std::endl;
		}
		else {
			std::cout << name << " takes " << damage << " damage and is defeated!" << std::endl;
		}
	}
	int getgold()const { return gold; };
	int getexperience()const { return experience; }
	std::string getname()const { return name; }
	void speciality(Player* player) {};

private:
	std::string name;
	int maxhealth;
	int health;
	int rawattack;
	int gold;
	int experience;
};
class Slime : public Enemy {
public:
	Slime(int playerlevel) :Enemy
	("Slime", 20 + playerlevel * 5, 5 + playerlevel, 10 + playerlevel * 2, 5 + playerlevel) {}
	void speciality(Player* player) {
		std::srand(static_cast<unsigned int>(std::time(nullptr)));
		if (std::rand() % 5 == 0) { // 20% chance to split
			std::cout << "The Slime splits into two smaller slimes!" << std::endl;
			Enemy* newSlime = new Slime(1); 
		}
	}
};
class Goblin : public Enemy {
public:
	Goblin(int playerlevel) : Enemy
	("Goblin", 30 + playerlevel * 10, 10 + playerlevel * 2, 20 + playerlevel * 5, 10 + playerlevel * 3) {}
	void speciality(Player* player) {
		std::srand(static_cast<unsigned int>(std::time(nullptr)));
		if (std::rand() % 4 == 0) { // 25% chance to steal gold
			int stolenGold = std::min(player->getgold(), 5 + player->getlevel() * 2);
			std::cout << "The Goblin steals " << stolenGold << " gold from you!" << std::endl;
			player->spendgold(stolenGold);
		}
	}
};
class Dragon : public Enemy {
public:
	Dragon(int playerlevel): Enemy
	("Dragon", 100 + playerlevel * 20, 20 + playerlevel * 5, 100 + playerlevel * 20, 50 + playerlevel * 10) {
	}
	void speciality(Player* player) {
		std::srand(static_cast<unsigned int>(std::time(nullptr)));
		if (std::rand() % 3 == 0) { // 33% chance to breathe fire
			int fireDamage = 15 + player->getlevel() * 5;
			std::cout << "The Dragon breathes fire, dealing " << fireDamage << " damage!" << std::endl;
			player->takedamage(fireDamage);
		}
	}
};
