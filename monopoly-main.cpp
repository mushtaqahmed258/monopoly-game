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
//void propHandle(Player& player, Place place);
enum eType {property, tax,comminty_chest, railroad, utility, chance};
class Player { //class name with capital 'P'
public:
	int id;
	Player (int n = 1):id(n){}
	std::string name;
	int pos = 0;//position
	int cash = 1500; //cash
	int debt = 0;
	int creditorID = -1;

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

	Player owner = players[0];  // Bank owns unpurchased properties

	int houses = 0;
	bool hotel = false;
	bool mortgaged = false;

	// Rent values:
	// [0] = No houses
	// [1] = 1 house
	// [2] = 2 houses
	// [3] = 3 houses
	// [4] = 4 houses
	// [5] = Hotel

	int rentSchedule[6] = {};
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
int lastDiceTotal = 0;

// Property setup
void setupPropertyData(Place board[]);

void setStreet(Place board[], int pos, int price,
	std::string color, int r0, int r1,
	int r2, int r3, int r4, int rh);

// Property handling
bool isPurchasable(Place& place);

void propHandle(Player& player, Place& place,
	Player players[], Place board[], int playerIndex,
	int diceTotal);

void buyProperty(Player& player, Place& place,
	Player players[]);

// Rent
int countRailroads(Place board[], int ownerID);
int countUtilities(Place board[], int ownerID);

bool ownsFullColorGroup(Place board[], int ownerID,
	std::string color);

int calculateRent(Place board[], int pos,
	int diceTotal);

void payRent(Player& player, Place& place,
	Player players[], Place board[], int diceTotal);

// Auction
void auctionProperty(Place& place, Player players[]);

// Mortgage
void mortgageProperty(Player& player, Place board[],
	int playerIndex);

void unmortgageProperty(Player& player, Place board[],
	int playerIndex);

// Trading
void tradeProperties(Player& player, Player players[],
	Place board[], int playerIndex);

// Property management menu
void propertyManagementMenu(Player& player, Player players[],
	Place board[], int playerIndex);



//void action(Player& player, Place& place);
void action(Player& player, Place board[], Player allPlayers[], int playerIndex);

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
	setupPropertyData(place);
	while (true) //main-loop
	{
		pTurn = pTurn%4;
		pTurn++;
		std::cout << "\n\nTurn of player : " << pTurn << "\n";
		//players[pTurn-1].turn();
		//std::cout << "Position = " << players[pTurn].pos << "\n\n";
		action(players[pTurn], place, players, pTurn);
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
			lastDiceTotal = 0;
			return 0;
		}
	} while (d1 == d2);
	lastDiceTotal = d1 + d2;
	return lastDiceTotal;
}
int updtPosition(int& position) {	
	return ((position + dieRoll()) % 40);
}
void action(Player& player, Place board[], Player allPlayers[], int playerIndex)
{
	player.turn();
	Place& landedPlace = board[player.pos];
	std::cout << "\n" << player.name
		<< " landed on: " << landedPlace.title << "\n";
	if (isPurchasable(landedPlace))
	{
		/*propHandle(player, landedPlace, allPlayers,
			board, playerIndex, lastDiceTotal);*/
	}

	propertyManagementMenu(player, allPlayers,
		board, playerIndex);
}
void setStreet(Place board[], int pos, int price,
	std::string color, int r0, int r1,
	int r2, int r3, int r4, int rh)
{
	board[pos].type = eType::property;
	board[pos].price = price;
	board[pos].color = color;

	board[pos].rent = r0;

	board[pos].rentSchedule[0] = r0;
	board[pos].rentSchedule[1] = r1;
	board[pos].rentSchedule[2] = r2;
	board[pos].rentSchedule[3] = r3;
	board[pos].rentSchedule[4] = r4;
	board[pos].rentSchedule[5] = rh;

	board[pos].owner = players[0];
	board[pos].houses = 0;
	board[pos].hotel = false;
	board[pos].mortgaged = false;
}
void setupPropertyData(Place board[])
{
	// BROWN
	setStreet(board, 1, 60, "Brown",
		2, 10, 30, 90, 160, 250);

	setStreet(board, 3, 60, "Brown",
		4, 20, 60, 180, 320, 450);


	// RAILROAD
	board[5].type = eType::railroad;
	board[5].price = 200;
	board[5].rent = 25;
	board[5].owner = players[0];

	board[15].type = eType::railroad;
	board[15].price = 200;
	board[15].rent = 25;
	board[15].owner = players[0];

	board[25].type = eType::railroad;
	board[25].price = 200;
	board[25].rent = 25;
	board[25].owner = players[0];

	board[35].type = eType::railroad;
	board[35].price = 200;
	board[35].rent = 25;
	board[35].owner = players[0];


	// LIGHT BLUE
	setStreet(board, 6, 100, "Light Blue",
		6, 30, 90, 270, 400, 550);

	setStreet(board, 8, 100, "Light Blue",
		6, 30, 90, 270, 400, 550);

	setStreet(board, 9, 120, "Light Blue",
		8, 40, 100, 300, 450, 600);


	// PINK
	setStreet(board, 11, 140, "Pink",
		10, 50, 150, 450, 625, 750);

	setStreet(board, 13, 140, "Pink",
		10, 50, 150, 450, 625, 750);

	setStreet(board, 14, 160, "Pink",
		12, 60, 180, 500, 700, 900);


	// UTILITIES
	board[12].type = eType::utility;
	board[12].price = 150;
	board[12].rent = 0;
	board[12].owner = players[0];

	board[28].type = eType::utility;
	board[28].price = 150;
	board[28].rent = 0;
	board[28].owner = players[0];


	// ORANGE
	setStreet(board, 16, 180, "Orange",
		14, 70, 200, 550, 750, 950);

	setStreet(board, 18, 180, "Orange",
		14, 70, 200, 550, 750, 950);

	setStreet(board, 19, 200, "Orange",
		16, 80, 220, 600, 800, 1000);


	// RED
	setStreet(board, 21, 220, "Red",
		18, 90, 250, 700, 875, 1050);

	setStreet(board, 23, 220, "Red",
		18, 90, 250, 700, 875, 1050);

	setStreet(board, 24, 240, "Red",
		20, 100, 300, 750, 925, 1100);


	// YELLOW
	setStreet(board, 26, 260, "Yellow",
		22, 110, 330, 800, 975, 1150);

	setStreet(board, 27, 260, "Yellow",
		22, 110, 330, 800, 975, 1150);

	setStreet(board, 29, 280, "Yellow",
		24, 120, 360, 850, 1025, 1200);


	// GREEN
	setStreet(board, 31, 300, "Green",
		26, 130, 390, 900, 1100, 1275);

	setStreet(board, 32, 300, "Green",
		26, 130, 390, 900, 1100, 1275);

	setStreet(board, 34, 320, "Green",
		28, 150, 450, 1000, 1200, 1400);


	// DARK BLUE
	setStreet(board, 37, 350, "Dark Blue",
		35, 175, 500, 1100, 1300, 1500);

	setStreet(board, 39, 400, "Dark Blue",
		50, 200, 600, 1400, 1700, 2000);


	// Reset development and mortgage information
	for (int i = 0; i < 40; i++)
	{
		if (isPurchasable(board[i]))
		{
			board[i].houses = 0;
			board[i].hotel = false;
			board[i].mortgaged = false;
		}
	}
}
bool isPurchasable(Place& place)
{
	return (
		place.type == eType::property ||
		place.type == eType::railroad ||
		place.type == eType::utility
		);
}
void buyProperty(Player& player, Place& place, Player players[])
{
	if (place.owner.id != 0)
	{
		std::cout << "This property is already owned.\n";
		return;
	}

	if (player.cash < place.price)
	{
		std::cout << "You do not have enough money to buy this property.\n";
		return;
	}

	player.cash -= place.price;
	players[0].cash += place.price;

	place.owner = player;

	std::cout << "\nCongratulations! You purchased "
		<< place.title << " for $" << place.price << ".\n";

	std::cout << "Your remaining cash: $" << player.cash << "\n";
}
int countRailroads(Place board[], int ownerID)
{
	int count = 0;

	for (int i = 0; i < 40; i++)
	{
		if (board[i].type == eType::railroad &&
			board[i].owner.id == ownerID)
		{
			count++;
		}
	}

	return count;
}
int countUtilities(Place board[], int ownerID)
{
	int count = 0;

	for (int i = 0; i < 40; i++)
	{
		if (board[i].type == eType::utility &&
			board[i].owner.id == ownerID)
		{
			count++;
		}
	}

	return count;
}
bool ownsFullColorGroup(Place board[], int ownerID, std::string color)
{
	int totalProperties = 0;
	int ownedProperties = 0;

	for (int i = 0; i < 40; i++)
	{
		if (board[i].type == eType::property &&
			board[i].color == color)
		{
			totalProperties++;

			if (board[i].owner.id == ownerID)
			{
				ownedProperties++;
			}
		}
	}

	return (totalProperties > 0 &&
		totalProperties == ownedProperties);
}
int calculateRent(Place board[], int pos, int diceTotal)
{
	Place& property = board[pos];

	int ownerID = property.owner.id;

	if (property.mortgaged)
	{
		return 0;
	}

	// RAILROAD RENT
	if (property.type == eType::railroad)
	{
		int count = countRailroads(board, ownerID);

		if (count == 1) return 25;
		if (count == 2) return 50;
		if (count == 3) return 100;
		if (count == 4) return 200;
	}


	// UTILITY RENT
	if (property.type == eType::utility)
	{
		int count = countUtilities(board, ownerID);

		if (count == 1)
		{
			return diceTotal * 4;
		}

		if (count == 2)
		{
			return diceTotal * 10;
		}
	}


	// STREET PROPERTY RENT
	if (property.type == eType::property)
	{
		int rentAmount = 0;

		if (property.hotel)
		{
			rentAmount = property.rentSchedule[5];
		}
		else
		{
			int houses = property.houses;

			if (houses < 0 || houses > 4)
			{
				return 0;
			}

			rentAmount = property.rentSchedule[houses];
		}

		if (property.houses == 0 &&
			!property.hotel &&
			ownsFullColorGroup(board, ownerID, property.color))
		{
			rentAmount *= 2;
		}

		return rentAmount;
	}

	return 0;
}
void payRent(Player& player, Place& place, Player players[], Place board[], int diceTotal)
{
	int ownerID = place.owner.id;

	if (ownerID == player.id)
	{
		std::cout << "You own this property. No rent required.\n";
		return;
	}

	if (place.mortgaged)
	{
		std::cout << "This property is mortgaged. No rent is due.\n";
		return;
	}

	int rentAmount = calculateRent(
		board, player.pos, diceTotal
	);

	if (rentAmount <= 0)
	{
		return;
	}

	std::cout << "\nRent for " << place.title
		<< " is $" << rentAmount << ".\n";

	if (player.cash >= rentAmount)
	{
		player.cash -= rentAmount;
		players[ownerID].cash += rentAmount;

		std::cout << player.name << " paid $"
			<< rentAmount << " rent.\n";
	}
	else
	{
		int unpaidAmount = rentAmount - player.cash;

		players[ownerID].cash += player.cash;
		player.cash = 0;

		player.debt = unpaidAmount;
		player.creditorID = ownerID;

		std::cout << "You cannot afford the full rent.\n";
		std::cout << "You paid all your remaining cash.\n";
		std::cout << "Remaining debt: $" << unpaidAmount << "\n";
	}
}
void auctionProperty(Place& place, Player players[])
{
	std::cout << "\n========== PROPERTY AUCTION ==========\n";
	std::cout << "Property: " << place.title << "\n";

	int highestBid = 0;
	int highestBidder = -1;

	bool passed[5] = { false, false, false, false, false };

	while (true)
	{
		bool someoneCanBid = false;

		for (int i = 1; i <= 4; i++)
		{
			if (i == highestBidder || passed[i])
			{
				continue;
			}

			someoneCanBid = true;

			std::cout << "\nPlayer " << i
				<< ", your cash: $" << players[i].cash << "\n";

			std::cout << "Current highest bid: $" << highestBid << "\n";
			std::cout << "Enter your bid (0 to pass): ";

			int bid;
			std::cin >> bid;

			if (bid == 0)
			{
				passed[i] = true;
			}
			else if (bid > highestBid && bid <= players[i].cash)
			{
				highestBid = bid;
				highestBidder = i;

				std::cout << "New highest bid: $" << highestBid << "\n";
			}
			else
			{
				std::cout << "Invalid bid. You have passed.\n";
				passed[i] = true;
			}
		}

		if (!someoneCanBid)
		{
			break;
		}
	}

	if (highestBidder == -1)
	{
		std::cout << "\nNo player bid for this property.\n";
		std::cout << "The Bank retains ownership.\n";
	}
	else
	{
		players[highestBidder].cash -= highestBid;
		players[0].cash += highestBid;

		place.owner = players[highestBidder];

		std::cout << "\nPlayer " << highestBidder
			<< " won the auction!\n";

		std::cout << "Winning bid: $" << highestBid << "\n";
	}
}
void mortgageProperty(Player& player, Place board[], int playerIndex)
{
	int boardPos;

	std::cout << "\nEnter board position to mortgage (1-40): ";
	std::cin >> boardPos;

	if (boardPos < 1 || boardPos > 40)
	{
		std::cout << "Invalid board position.\n";
		return;
	}

	boardPos--;

	Place& property = board[boardPos];

	if (!isPurchasable(property) ||
		property.owner.id != player.id)
	{
		std::cout << "You do not own this property.\n";
		return;
	}

	if (property.mortgaged)
	{
		std::cout << "This property is already mortgaged.\n";
		return;
	}

	if (property.type == eType::property)
	{
		for (int i = 0; i < 40; i++)
		{
			if (board[i].type == eType::property &&
				board[i].color == property.color &&
				(board[i].houses > 0 || board[i].hotel))
			{
				std::cout << "You must sell all buildings in this "
					<< "color group before mortgaging.\n";
				return;
			}
		}
	}

	int mortgageValue = property.price / 2;

	property.mortgaged = true;

	player.cash += mortgageValue;
	players[0].cash -= mortgageValue;

	std::cout << property.title << " has been mortgaged.\n";
	std::cout << "You received $" << mortgageValue << ".\n";
}
void unmortgageProperty(Player& player, Place board[], int playerIndex)
{
	int boardPos;

	std::cout << "\nEnter board position to unmortgage (1-40): ";
	std::cin >> boardPos;

	if (boardPos < 1 || boardPos > 40)
	{
		std::cout << "Invalid board position.\n";
		return;
	}

	boardPos--;

	Place& property = board[boardPos];

	if (!isPurchasable(property) ||
		property.owner.id != player.id)
	{
		std::cout << "You do not own this property.\n";
		return;
	}

	if (!property.mortgaged)
	{
		std::cout << "This property is not mortgaged.\n";
		return;
	}

	int mortgageValue = property.price / 2;

	int payment = (mortgageValue * 11 + 9) / 10;

	if (player.cash < payment)
	{
		std::cout << "You do not have enough money to unmortgage it.\n";
		return;
	}

	player.cash -= payment;
	players[0].cash += payment;

	property.mortgaged = false;

	std::cout << property.title << " is now unmortgaged.\n";
	std::cout << "You paid $" << payment << ".\n";
}
void tradeProperties(Player& player, Player players[], Place board[], int playerIndex)
{
	int otherID;

	std::cout << "\n========== PROPERTY TRADE ==========\n";

	std::cout << "Enter the ID of the player you want to trade with (1-4): ";
	std::cin >> otherID;

	if (otherID < 1 || otherID > 4 || otherID == playerIndex)
	{
		std::cout << "Invalid player selection.\n";
		return;
	}

	Player& otherPlayer = players[otherID];

	std::cout << "\nTrading with Player " << otherID << "\n";

	std::cout << "Your cash: $" << player.cash << "\n";
	std::cout << "Other player's cash: $" << otherPlayer.cash << "\n";

	int myPos, otherPos;

	std::cout << "\nEnter your property board position (1-40). "
		<< "Enter 0 if you are not offering a property: ";
	std::cin >> myPos;

	std::cout << "Enter the other player's property board position (1-40). "
		<< "Enter 0 if you are not requesting a property: ";
	std::cin >> otherPos;

	Place* myProperty = nullptr;
	Place* otherProperty = nullptr;

	if (myPos != 0)
	{
		if (myPos < 1 || myPos > 40)
		{
			std::cout << "Invalid board position.\n";
			return;
		}

		myProperty = &board[myPos - 1];

		if (!isPurchasable(*myProperty) ||
			myProperty->owner.id != player.id)
		{
			std::cout << "You do not own that property.\n";
			return;
		}

		if (myProperty->mortgaged ||
			myProperty->houses > 0 ||
			myProperty->hotel)
		{
			std::cout << "You cannot trade a mortgaged property "
				<< "or a property with buildings.\n";
			return;
		}
	}

	if (otherPos != 0)
	{
		if (otherPos < 1 || otherPos > 40)
		{
			std::cout << "Invalid board position.\n";
			return;
		}

		otherProperty = &board[otherPos - 1];

		if (!isPurchasable(*otherProperty) ||
			otherProperty->owner.id != otherPlayer.id)
		{
			std::cout << "The other player does not own that property.\n";
			return;
		}

		if (otherProperty->mortgaged ||
			otherProperty->houses > 0 ||
			otherProperty->hotel)
		{
			std::cout << "You cannot trade a mortgaged property "
				<< "or a property with buildings.\n";
			return;
		}
	}

	if (myProperty == nullptr && otherProperty == nullptr)
	{
		std::cout << "You must include at least one property in the trade.\n";
		return;
	}

	int cashFromMe, cashFromOther;

	std::cout << "\nEnter the amount of cash you will give: $";
	std::cin >> cashFromMe;

	std::cout << "Enter the amount of cash the other player will give: $";
	std::cin >> cashFromOther;

	if (cashFromMe < 0 || cashFromOther < 0)
	{
		std::cout << "Invalid cash amount.\n";
		return;
	}

	if (player.cash < cashFromMe ||
		otherPlayer.cash < cashFromOther)
	{
		std::cout << "One of the players does not have enough cash.\n";
		return;
	}

	char confirm;

	std::cout << "\nConfirm this trade? (y/n): ";
	std::cin >> confirm;

	if (confirm != 'y' && confirm != 'Y')
	{
		std::cout << "Trade cancelled.\n";
		return;
	}

	player.cash -= cashFromMe;
	otherPlayer.cash += cashFromMe;

	otherPlayer.cash -= cashFromOther;
	player.cash += cashFromOther;

	if (myProperty != nullptr)
	{
		myProperty->owner = otherPlayer;
	}

	if (otherProperty != nullptr)
	{
		otherProperty->owner = player;
	}

	std::cout << "\nTrade completed successfully!\n";
	std::cout << "Your remaining cash: $" << player.cash << "\n";
	std::cout << "Other player's remaining cash: $"
		<< otherPlayer.cash << "\n";
}
void propertyManagementMenu(Player& player, Player players[], Place board[], int playerIndex)
{
	int choice;

	do
	{
		std::cout << "\n========== PROPERTY MANAGEMENT ==========\n";

		std::cout << "1. Mortgage a property\n";
		std::cout << "2. Unmortgage a property\n";
		std::cout << "3. Trade properties\n";
		std::cout << "0. Exit property management\n";

		std::cout << "Enter your choice: ";
		std::cin >> choice;

		switch (choice)
		{
		case 1:
			mortgageProperty(player, board, playerIndex);
			break;

		case 2:
			unmortgageProperty(player, board, playerIndex);
			break;

		case 3:
			tradeProperties(player, players, board, playerIndex);
			break;

		case 0:
			std::cout << "Leaving property management.\n";
			break;

		default:
			std::cout << "Invalid choice. Try again.\n";
		}

	} while (choice != 0);
}
