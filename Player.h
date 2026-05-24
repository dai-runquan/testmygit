#pragma once

#include <string>
#include <iostream>
#include "Equipment.h"

class Enemy;

class Player {
public:
	Player(std::string n) :name(n) {};
	~Player() {};
	void displayStats();
	void equipweapon(Equipment* weapon);
	void equiparmor(Equipment* armor);
	int finalattack()const;
	int finaldefense()const;
	int takedamage(int enemyattack);
	int getgold()const { return gold; }
	int getexperience()const { return experience; }
	int getlevel()const { return level; }
	void attack(Enemy* enemy);
	void heal();
	void gainexperience(int exp);
	void gaingold(int gold);
	void levelup();
	void spendgold(int amount);
	bool isdead()const;
	bool canlevelup()const;
	bool canbuy(Equipment* item)const;

private:
	std::string name;
	int maxhealth;
	int health;
	int basicattack;
	int basicdefense;
	int gold;
	int experience;
	int level;
	int exptonextlevel;
	int weaponattack;
	int armordefense;
	Equipment* weapon{ nullptr };
	Equipment* armor{ nullptr };
};