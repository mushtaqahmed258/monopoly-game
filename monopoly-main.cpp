#include<iostream>
#include<vector>
#include<string>
#include<cstdlib>
#include<ctime>
#include<iomanip>

int n = 0;
int pTurn = 0; //which players turn is it
int dieRoll();
int updtPosition(int& position);
void propHandle(Player& player, Place place);

enum eType {
	property, tax,comminty_chest, railroad, utility, chance, 
};

class Player { //class name with capital 'P'
public:
	int id;
	Player (int n = 1):id(n){}
	std::string name;
	int pos = 0;//position
	int cash = 1500; //cash

	void turn() {
		pos = updtPosition(pos);
	}
};
/*std::cout << "How many players : ";
std::cin >> n;
std::vector<Player> players; //vector name with small 'p'*/
constexpr int z = 5;
Player players[5];

class Place {
public: 
	std::string title;
	eType type;
	int price = 0;
	std::string color = "None";
	int rent = 0;
	Player owner = players[0];
};

/*class Property {
public:
	int id;
	std::string name;
	std::string color;

	int price;
	Player owner;

	int houses;
	bool hotel;
	bool mortgage;

	int rent[6];

	Property()
	{
		owner = players[0];
		houses = 0;
		mortgage = false;
		hotel = false;
	}

};
Property properties[28];*/


void action(Player& player, Place& place);

int main() {
	std::srand(static_cast<unsigned int>(time(0)));//seeding srand
	std::cout << "======== <<< Monopoly Game >>> ========.\n";
	std::cout << "Start the game!!\n";
	players[0] = Player(0);
	players[0].name= "Bank";
	players[0].cash= 6000;//bank cash
	
	for (int i = 1;i < 5;i++) {//making objects for each player
		players[i] = Player(i);
		std::cout << "Player initiated\n";
	}
	Place place[40]{
		{"Go",eType::chance},
		{"MEDITERRANEAN AVENUE",eType::property,60,"Brown"},
		{"COMMUNITY CHEST",eType::comminty_chest},
		{"BALTIC AVENUE",eType::property,60,0},
		{"INCOME TAX",eType::tax,0,"None",200},
		{"READING RAILROD",eType::railroad,200},
		{"ORIETAL AVENUE",eType::property,100,"Blue"},
		{"CHANCE",eType::chance},
		{"VERMONT AVENUE",eType::property,100,"Blue"},
		{"CONNECTICUT AVENUE",eType::property,120,"Blue"},
		{"JAIL"},
		{"ST.CHARLES PLACE",eType::property,140,"Pink"},
		{"ELECTRIC COMPANY",eType::utility,150},
		{"STATES AVENUE",eType::property,0,"Pink"},
		{"VIRGINIA AVENUE",eType::property,0,"Pink"},
		{"PENNSYLVANIA RAILROAD",eType::railroad,0,0},
		{"ST. JAMES PALACE",eType::property,180,"Orange"},
		{"COMMUNITY CHEST",eType::comminty_chest,0,0},
		{"TENNESSEE AVENUE",eType::property,180,"Orange"},
		{"NEW YORK AVENUE",eType::property,200,"Orange"},
		{"FREE PARKING",eType::utility,0,0},
		{"KENTUCKY AVENUE",eType::property,220,"Red"},
		{"CHANCE",eType::chance,0,0},
		{"INDIANA AVENUE",eType::property,220,"Red"},
		{"ILLINOIS AVENUE",eType::property,240,"Red"},
		{"B. & O. RAILROAD",eType::railroad,0,0},
		{"ATLANTIC AVENUE",eType::property,260,"Yellow"},
		{"VENTNOR AVENUE",eType::property,260,"Yellow"},
		{"WATER WORKS",eType::utility},
		{"MARVIN GARDENS",eType::property,280,"Yellow"},
		{"GO TO JAIL"},//check
		{"PACIFIC AVENUE",eType::property,300,"Green"},
		{"NORTH CAROLINA AVENUE",eType::property,300,"Green"},
		{"COMMUNITY CHEST",eType::comminty_chest},
		{"PENNSYLVANIA AVENUE",eType::property,320,"Green"},
		{"SHORT LINE",eType::railroad},
		{"CHANCE",eType::chance},
		{"PARK PLACE",eType::property,350,"Dblue"},
		{"LUXURY TAX",eType::tax,0,0},
		{"BOARDWALK",eType::property,400,"Dblue"},
	};
	while (true) //main-loop
	{
		pTurn = pTurn%4;
		pTurn++;
		std::cout << "\n\nTurn of player : " << pTurn << "\n";
		//players[pTurn-1].turn();
		//std::cout << "Position = " << players[pTurn].pos << "\n\n";
		action(players[pTurn]);
		if (pTurn>=4) {
			break;
		}
	}
}
int dieRoll() {//simply returns the final sum, after checking three times same case.
	int count = 1, d1 = 0, d2 = 0;
	do {
		d1 += std::rand() % 6 + 1;
		d2 += std::rand() % 6 + 1;
		std::cout << "Die rolls are : " << d1 << " and : " << d2 << "\n";
		count++;
		if (count == 3) {
			std::cout << "Rolled three times!";
			d1 = 0;d2 = 0;
			return 0;
		}
	} while (d1 == d2);
	return (d1+d2);
}
int updtPosition(int& position) {	
	return ((position + dieRoll()) % 40);
}
void action(Player& player) {
	player.turn();
	Place place;
	std::cout << player.name << " landed on : " << place.title;
	switch (place.type) {
	case property:
		propHandle(players[pTurn], place);
	}
}
void propHandle(Player& player, Place place) {
	//if property.owner == player[0] start bidding
	// place.rent
	//ask want to sell...
	//if yes change the place.owner
	//wants to upgrade. if possible then change the place.rent place.price

}