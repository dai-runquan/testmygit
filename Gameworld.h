#include<string>
class Gameworld {
public:
	Gameworld() {};
	~Gameworld() {};
	enum Area { TOWN, FOREST, DUNGEON };
	Area currentarea;
	std::string getareaname() const {
		switch (currentarea) {
		case TOWN:
			return "Town";
		case FOREST:
			return "Forest";
		case DUNGEON:
			return "Dungeon";
		default:
			return "Unknown Area";
		}
	}
	int getarealevel() const {
		switch (currentarea) {
		case TOWN:
			return 1;
		case FOREST:
			return 2;
		case DUNGEON:
			return 3;
		default:
			return 0;
		}
	}
};