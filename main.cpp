#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include "Player.h"
#include "Enemy.h"
#include "Shop.h"
#include "Gameworld.h"
int main() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	std::cout << "Welcome to the RPG Game!" << std::endl;
	std::cout << "You are a brave adventurer in a world of danger and treasure." << std::endl;
	std::cout << "Your mission is to explore the world, fight enemies, and collect gold." << std::endl;
	std::cout << "Good luck!" << std::endl;
	std::cout << "Enter your character's name: ";
	std::string playerName;
	std::getline(std::cin, playerName);
	Player player(playerName);
	Gameworld world;
	world.currentarea = Gameworld::TOWN;
	Shop shop;
	shop.visitshop(&player);
	while (true) {
		std::cout << "You are in the " << world.getareaname() << ". What would you like to do?" << std::endl;
		std::cout << "1: Explore\n2: Visit shop\n3: Display stats\n4: Exit game\nChoose an option: ";
		int choice;
		std::cin >> choice;
		switch (choice) {
		case 1:
			if (world.currentarea == Gameworld::TOWN) {
				std::cout << "You explore the town and find a Goblin!" << std::endl;
				Goblin goblin(player.getlevel());
				while (goblin.isalive() && !player.isdead()) {
					player.attack(&goblin);
					if (goblin.isalive()) {
						goblin.attack(&player);
					}
				}
				if (!player.isdead()) {
					player.gainexperience(goblin.getexperience());
					player.gaingold(goblin.getgold());
				}
			}
			else if (world.currentarea == Gameworld::FOREST) {
				std::cout << "You explore the forest and encounter a Slime!" << std::endl;
				Slime slime(player.getlevel());
				while (slime.isalive() && !player.isdead()) {
					player.attack(&slime);
					if (slime.isalive()) {
						slime.attack(&player);
						slime.speciality(&player);
					}
				}
				if (!player.isdead()) {
					player.gainexperience(slime.getexperience());
					player.gaingold(slime.getgold());
				}
			}
			else if (world.currentarea == Gameworld::DUNGEON) {
				std::cout << "You explore the dungeon and face a powerful Goblin King!" << std::endl;
				Goblin goblinKing(player.getlevel() + 5);
				while (goblinKing.isalive() && !player.isdead()) {
					player.attack(&goblinKing);
					if (goblinKing.isalive()) {
						goblinKing.attack(&player);
					}
				}
				if (!player.isdead()) {
					player.gainexperience(goblinKing.getexperience());
					player.gaingold(goblinKing.getgold());
				}
			}
			break;
		case 2:
			shop.visitshop(&player);
			break;
		case 3:
			player.displayStats();
			break;
		case 4:
			std::cout << "Goodbye!" << std::endl;
			return 0;
		default:
			std::cout << "Invalid option." << std::endl;
			break;
		}
	}
}
