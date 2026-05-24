#include <string>
#include <vector>
#include <memory>
#include "Equipment.h"
#include "Player.h"
class Shop {
public:
	Shop();
	~Shop() {};
	void visitshop(Player* player);
	void displayitems();
	void buyweapons(Player* player, Equipment* item);
	void buyarmors(Player* player, Equipment* item);
	void mendweapons(Player* player, Equipment* item);
	void mendarmors(Player* player, Equipment* item);
	std::string getitemname(Equipment* item)const { return item->getname(); }
private:
	std::vector<std::unique_ptr<Equipment>> weapons;
	std::vector<std::unique_ptr<Equipment>> armors;
};

