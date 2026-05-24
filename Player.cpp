#include "Player.h"
#include "Enemy.h"
#include <algorithm>
#include <iostream>
void Player::displayStats() {
	std::cout << "Player: " << name << "\nLevel: " << level << "\nHealth: " << health << "/" << maxhealth
		<< "\nAttack: " << finalattack() << "\nDefense: " << finaldefense() << "\nGold: " << gold
		<< "\nExperience: " << experience << "/" << exptonextlevel << std::endl;
}
void Player::equipweapon(Equipment* newWeapon) {
	weapon = newWeapon; 
	std::cout << name << " 装锟斤拷锟斤拷 " << weapon->getname() << "!\n";
}
void Player::equiparmor(Equipment* newArmor) {
	armor = newArmor; 
	std::cout << name << " 装锟斤拷锟斤拷 " << armor->getname() << "!\n";
}
int Player::finalattack()const {
	int bonse = weapon ? weaponattack : 0;
	return basicattack + bonse;
}
int Player::finaldefense()const {
	int bonse = armor ? armordefense : 0;
	return basicdefense + bonse;
}
int Player::takedamage(int enemyattack) {
	int damage = std::max(0, enemyattack - finaldefense());
	health -= damage;
	if (health > 0) {
		std::cout << name << " takes " << damage << " damage! Remaining health: " << health << std::endl;
	}
	else {
		std::cout << name << " takes " << damage << " damage and is defeated!" << std::endl;
	}
	return damage;
}
void Player::attack(Enemy* enemy) {
	std::cout << name << " attacks " << enemy->getname() << " for " << finalattack() << " damage!" << std::endl;
	enemy->takedamage(finalattack());
}
void Player::heal() {
	int healAmount = 20 + level * 5;
	health = std::min(maxhealth, health + healAmount);
}
void Player::gainexperience(int exp) {
	experience += exp;
	std::cout << name << " gains " << exp << " experience points!" << std::endl;
	if (canlevelup()) {
		levelup();
	}
}
void Player::gaingold(int gold) {
	this->gold += gold;
	std::cout << name << " gains " << gold << " gold!" << std::endl;
}
void Player::levelup() {
	level++;
	experience = 0;
	exptonextlevel += 50;
	maxhealth += 20;
	health = maxhealth;
	basicattack += 5;
	basicdefense += 5;
	std::cout << name << " leveled up to level " << level << "! Stats increased!" << std::endl;
}
void Player::spendgold(int amount) {
	if (amount > gold) {
		std::cout << "Not enough gold!" << std::endl;
		return;
	}
	gold -= amount;
}
bool Player::isdead()const {
	return health <= 0;
}
bool Player::canlevelup()const {
	return experience >= exptonextlevel;
}
bool Player::canbuy(Equipment* item)const {
	return gold >= item->getprice();
}

