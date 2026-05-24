#include<iostream>
#include "Shop.h"
Shop::Shop() {
	weapons.push_back(std::make_unique<Equipment>("Bow", 8, 0, 80));
	weapons.push_back(std::make_unique<Equipment>("Sword", 10, 0, 100));
	weapons.push_back(std::make_unique<Equipment>("Axe", 15, 0, 150));
	armors.push_back(std::make_unique<Equipment>("Leather Armor", 0, 5, 80));
	armors.push_back(std::make_unique<Equipment>("Chainmail", 0, 10, 100));
	armors.push_back(std::make_unique<Equipment>("Plate Armor", 0, 15, 150));
}
void Shop::visitshop(Player* player) {
	std::cout << "Welcome to the shop! Here you can buy and mend your equipment." << std::endl;
	player->displayStats();
	while (true) {
		std::cout << "0: Exit shop\n1:Buy weapons\n2:Buy armors\n3:Mend weapons\n4:Mend armor\n5:Display items\nChoose an option\n";
		int choice;
		std::cin >> choice;
		switch (choice) {
		case 0:
			std::cout << "Thank you for visiting the shop!" << std::endl;
			return;
		case 1:
			buyweapons(player, nullptr);
			break;
		case 2:
			buyarmors(player, nullptr);
			break;
		case 3:
			mendweapons(player, nullptr);
		}
	}
}
void Shop::displayitems() {
	std::cout << "Weapons for sale:" << std::endl;
	for (const auto& weapon : weapons) {
		std::cout << weapon->getname() << " - Attack: " << weapon->getattack() << ", Price: " << weapon->getprice() << " gold" << std::endl;
	}
	std::cout << "Armors for sale:" << std::endl;
	for (const auto& armor : armors) {
		std::cout << armor->getname() << " - Defense: " << armor->getdefense() << ", Price: " << armor->getprice() << " gold" << std::endl;
	}
}
void Shop::buyweapons(Player* player, Equipment* item) {
	std::cout << "Enter the number of the item you want to buy: ";
	for (size_t i = 0; i < weapons.size(); ++i) {
		std::cout << i + 1 << ": " << weapons[i]->getname() << " - Attack: " << weapons[i]->getattack() << ", Price: " << weapons[i]->getprice() << " gold" << std::endl;
	}
	int choice;
	std::cin >> choice;
	if (choice < 1 || choice > weapons.size()) {
		std::cout << "Invalid choice." << std::endl;
		return;
	}
	Equipment* selectedWeapon = weapons[choice - 1].get();
	if (player->canbuy(selectedWeapon)) {
		player->spendgold(selectedWeapon->getprice());
		player->equipweapon(selectedWeapon);
		std::cout << "You bought " << selectedWeapon->getname() << "!" << std::endl;
	}
	else {
		std::cout << "You don't have enough gold to buy " << selectedWeapon->getname() << "." << std::endl;
	}
}
void Shop::buyarmors(Player* player, Equipment* item) {
	std::cout << "Enter the number of the item you want to buy: ";
	for (size_t i = 0; i < armors.size(); ++i) {
		std::cout << i + 1 << ": " << armors[i]->getname() << " - Defense: " << armors[i]->getdefense() << ", Price: " << armors[i]->getprice() << " gold" << std::endl;
	}
	int choice;
	std::cin >> choice;
	if (choice < 1 || choice > armors.size()) {
		std::cout << "Invalid choice." << std::endl;
		return;
	}
	Equipment* selectedArmor = armors[choice - 1].get();
	if (player->canbuy(selectedArmor)) {
		player->spendgold(selectedArmor->getprice());
		player->equiparmor(selectedArmor);
		std::cout << "You bought " << selectedArmor->getname() << "!" << std::endl;
	}
	else {
		std::cout << "You don't have enough gold to buy " << selectedArmor->getname() << "." << std::endl;
	}
}
void Shop::mendweapons(Player* player, Equipment* item) {
	if (item == nullptr) {
		std::cout << "You have no weapon equipped to mend." << std::endl;
		return;
	}
	std::cout << "Mending " << item->getname() << " will cost" << (5 - item->getdurability()) * item->getprice()/4 << " gold. Do you want to mend it? (y/n) ";
	char choice;
	std::cin >> choice;
	if (choice == 'y' || choice == 'Y') {
		int mendCost = (5 - item->getdurability()) * item->getprice() / 4;
		if (player->getgold() >= mendCost) {
			player->spendgold(mendCost);
			while (item->getdurability() < 5) {
				item->reduceDurability();
			}
			std::cout << "Your " << item->getname() << " has been mended!" << std::endl;
		}
		else {
			std::cout << "You don't have enough gold to mend " << item->getname() << "." << std::endl;
		}
	}
	else {
		std::cout << "You chose not to mend " << item->getname() << "." << std::endl;
	}
}
void Shop::mendarmors(Player* player, Equipment* item) {
	if (item == nullptr) {
		std::cout << "You have no armor equipped to mend." << std::endl;
		return;
	}
	std::cout << "Mending " << item->getname() << " will cost" << (5 - item->getdurability()) * item->getprice() / 4 << " gold. Do you want to mend it? (y/n) ";
	char choice;
	std::cin >> choice;
	if (choice == 'y' || choice == 'Y') {
		int mendCost = (5 - item->getdurability()) * item->getprice() / 4;
		if (player->getgold() >= mendCost) {
			player->spendgold(mendCost);
			while (item->getdurability() < 5) {
				item->reduceDurability();
			}
			std::cout << "Your " << item->getname() << " has been mended!" << std::endl;
		}
		else {
			std::cout << "You don't have enough gold to mend " << item->getname() << "." << std::endl;
		}
	}
	else {
		std::cout << "You chose not to mend " << item->getname() << "." << std::endl;
	}
}

