#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Monster;

class Player
{
protected:
	string name;
	int job;
	int level;
	int hp;
	int mp;
	int power;
	int defense;

	int calculateDamage(Monster* monster);

public:
	Player(string name, int hp, int mp, int power, int defense)
	{
		this->name = name;
		this->job = 0;
		this->level = 1;
		this->hp = hp;
		this->mp= mp;
		this->power = power;
		this->defense = defense;
	}

	int getHP()
	{
		return hp;
	}

	int getDefense()
	{
		return defense;
	}

	void takeDamage(int damage)
	{
		int beforeHP = hp;

		hp -= damage;

		cout << name << "이(가) " << damage << " 데미지를 받았습니다!" << endl;
		cout << name << " HP: " << beforeHP << " -> " << hp << endl;
	}

	virtual void attack(Monster* monster) = 0;
	virtual ~Player()
	{

	}
};

class Warrior : public Player
{
public:
	Warrior(string name, int hp, int mp, int power, int defense)
		: Player(name, hp, mp, power, defense)
	{
		cout << "* 전사로 전직하였습니다. (공격력 +30)" << endl;
	}

	void attack(Monster* monster) override;

};



class Magician : public Player
{
public:
	Magician(string name, int hp, int mp, int power, int defense)
		: Player(name, hp, mp, power, defense)
	{
		cout << "* 마법사로 전직하였습니다. (MP +30)" << endl;
	}

	void attack(Monster* monster) override;

};


class Thief : public Player
{
public:
	Thief(string name, int hp, int mp, int power, int defense)
		: Player(name, hp, mp, power, defense)
	{
		cout << "* 도적으로 전직하였습니다. (공격력 +30)" << endl;
	}

	void attack(Monster* monster) override;

};
	
class Archer : public Player
{
public:
	Archer(string name, int hp, int mp, int power, int defense)
		: Player(name, hp, mp, power, defense)
	{
		cout << "* 궁수로 전직하였습니다. (공격력 +30)" << endl;
	}

	void attack(Monster* monster) override;
};


class Monster
{
protected:
	string name;
	int hp;
	int power; 
	int defense;
	string dropItemName;
	int dropItemPrice;

public:
	Monster(string n, int h, int p, int d, string itemName, int itemPrice)
	{
		name = n;
		hp = h;
		power = p;
		defense = d;
		dropItemName = itemName;
		dropItemPrice = itemPrice;
	}

	string getName()
	{
		return name;
	}

	int getHP()
	{
		return hp;
	}

	int getDefense()
	{
		return defense;
	}

	string getDropItemName()
	{
		return dropItemName;
	}

	int getDropItemPrice() const
	{
		return dropItemPrice;
	}

	void takeDamage(int damage)
	{
		int beforeHP = hp;

		hp -= damage;

		cout << name << "에게 " << damage << " 데미지!" << endl;
		cout << name << " HP: " << beforeHP << " -> " << hp << endl;
	}
	void attack(Player* player);
};

void Monster::attack(Player* player)
{
	cout << name << "이(가) 공격합니다!" << endl;

	int damage = power - player->getDefense();

	if (damage <= 0)
	{
		damage = 1;
	}


	player->takeDamage(damage);
}

int Player::calculateDamage(Monster* monster)
{
	int damage = power - monster->getDefense();

	if (damage <= 0)
	{
		damage = 1;
	}

	return damage;
}

void Warrior::attack(Monster* monster)
{
	cout << "* 검을 휘두른다!" << endl;

	int damage = calculateDamage(monster);

	monster->takeDamage(damage);
}


void Magician::attack(Monster* monster)
{
	cout << "* 파이어볼을 발사한다!" << endl;

	int damage = calculateDamage(monster);

	monster->takeDamage(damage);
}

void Thief::attack(Monster* monster)
{
	cout << "* 단검을 휘두른다!" << endl;
	
	int damage = calculateDamage(monster);

	monster->takeDamage(damage);
}

void Archer::attack(Monster* monster)
{
	cout << "* 화살을 발사한다!" << endl;

	int damage = calculateDamage(monster);

	monster->takeDamage(damage);
}

void printStatus(string name, int stat[]);
void printPlayerStatus(string name, string jobName, int level, int stat[]);
void CharacterUpgrade(int stat[]);
void printInfo(Player* player, string name, string jobName);
void Dungeon(Player* player, string name, string jobName);
void AlchemyWorkshop(Player* player, string name, string jobName);
void ShowAllRecipes();
void SearchByName(string PotionName);
void SearchByIngredient(string Ingredient);


struct Item 
{
	string name;
	int price = 0;

	void PrintInfo() const;
};

vector<Item> inventory;

int main() 
{
	const int SIZE = 4;
	int stat[SIZE] = { 0 };
	int job;
	int level = 1;
	
	string name;

	cout << "===========================================" << endl;
	cout << "[ 던전 탈출 텍스트 RPG ]" << endl;
	cout << "===========================================" << endl;
	cout << " " << endl;

	cout << "용사의 이름을 입력해주세요: ";
	getline(cin, name);
	cout << " " << endl;
 
	while (true)
	{
		cout << "HP와 MP를 입력해주세요: ";
		cin >> stat[0] >> stat[1];

		if (stat[0] > 50 && stat[1] > 50)
		{
			break;
		}
		else
		{
			cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요." << endl;
		}
	}

	while(true)
	{
		cout << "공격력과 방어력을 입력해주세요: ";
		cin >> stat[2] >> stat[3];

		if (stat[2] >= 50 && stat[3] >= 50)
		{
			break;
		}
		else
		{
			cout << "공격력이나 방어력이 너무 작습니다. 다시 입력해주세요." << endl;
		}

	}

	printStatus(name, stat);
	
	cout << endl;

	CharacterUpgrade(stat);

	cout << endl;

	cout << "<전직 시스템>" << endl;
	cout << name << "님, 직업을 선택해주세요!" << endl;
	cout << 1 << ". 전사" << " ";
	cout << 2 << ". 마법사" << " ";
	cout << 3 << ". 도적" << " ";
	cout << 4 << ". 궁수" << endl;
	cout << "선택: ";
	cin >> job;

	Player* player = nullptr;

	switch (job)
	{
	case 1:
		stat[2] += 30;
		player = new Warrior(name, stat[0], stat[1], stat[2], stat[3]);
		break;

	case 2:
		stat[1] += 30;
		player = new Magician(name, stat[0], stat[1], stat[2], stat[3]);
		break;

	case 3:
		stat[2] += 30;
		player = new Thief(name, stat[0], stat[1], stat[2], stat[3]);
		break;

	case 4:
		stat[2] += 30;
		player = new Archer(name, stat[0], stat[1], stat[2], stat[3]);
		break;

	default:
		cout << "잘못된 직업 선택입니다." << endl;
		return 0;
	}

	string jobName;

	switch (job)
	{
	case 1:
		jobName = "전사";
		break;

	case 2:
		jobName = "마법사";
		break;

	case 3:
		jobName = "도적";
		break;

	case 4:
		jobName = "궁수";
		break;
	}

	printPlayerStatus(name, jobName, level, stat);

	cout << endl;

	printInfo(player, name, jobName);

	return 0;
}

void printInfo(Player* player, string name, string jobName)
{
	int choice = 0;

	while (true)
	{
		cout << endl;
		cout << "=== 메인 메뉴 ===" << endl;
		cout << "1. 던전 입장" << endl;
		cout << "2. 인벤토리 확인" << endl;
		cout << "3. 포션 제작소" << endl;
		cout << "0. 게임 종료" << endl;
		cout << endl;
		cout << "선택: ";

		cin >> choice;

		switch (choice)
		{
			case 1:
				Dungeon(player, name, jobName);
				break;

			case 2:
				cout << "=== 인벤토리 ===" << endl;

				for (const Item& item : inventory)
				{
					cout << item.name << "(" << item.price << "G)" << endl;
				}

				break;

			case 3:
				AlchemyWorkshop(player, name, jobName);
				break;

			case 0:
				delete player;
				cout << "게임을 종료합니다." << endl;
				return;

			default:
				break;
		}
	}
}

void printStatus(string name, int stat[])
{
	cout << " " << endl;
	cout << "===========================================" << endl;
	cout << name << "의 현재 능력치" << endl;
	cout << "===========================================" << endl;
	cout << " " << endl;
	cout << "HP: " << stat[0] << " ";
	cout << "MP: " << stat[1] << endl;
	cout << "공격력: " << stat[2] << " ";
	cout << "방어력: " << stat[3] << endl;
}

void printPlayerStatus(string name, string jobName, int level, int stat[])
{
	cout << "------------------------------------" << endl;
	cout << "닉네임: " << name << " " << "|" << " " << "직업: " << jobName << " " << " | " << " " << "Lv." << level << endl;
	cout << "HP: " << stat[0] << " " << "|" << " " << "MP: " << stat[1] << " " << "|" << " " << "공격력: " << stat[2] << " " << "|" << " " << "방어력: " << stat[3] << endl;
	cout << "------------------------------------" << endl;
}

void CharacterUpgrade(int stat[])
{
	int HPPotion = 5;
	int MPPotion = 5;
	int choice = 0;

	cout << "* HP 포션 5개, MP 포션 5개가 기본 지급되었습니다." << endl;
	cout << "===========================================" << endl;
	cout << "<캐릭터 강화>" << endl;
	cout << "1. HP UP" << " ";
	cout << "2. MP UP" << " ";
	cout << "3. 공격력 2배" << " " << endl;
	cout << "4. 방어력 2배" << " ";
	cout << "5. 현재 능력치" << " ";
	cout << "0.게임 시작" << endl;
	cout << "===========================================" << endl;
	

	bool IsGameStart = false;

	while (!IsGameStart)
	{
		cout << "번호를 선택하세요: ";
		cin >> choice;

		switch (choice)
		{
			case 1:
				if (HPPotion > 0)
				{
					stat[0] += 20;
					HPPotion--;

					cout << "* HP가 20 증가했습니다." << endl;
					cout << "(남은 HP 포션 : " << HPPotion << "개)" << endl;
				}
				else
				{
					cout << "* 남아있는 HP 포션이 없습니다." << endl;
				}
				break;

			case 2:
				if (MPPotion > 0)
				{
					stat[1] += 20;
					MPPotion--;

					cout << "* MP가 20 증가했습니다." << endl;
					cout << "(남은 MP 포션 : " << MPPotion << "개)" << endl;
				}
				else
				{
					cout << "남아있는 MP 포션이 없습니다." << endl;
				}
				break;

			case 3:
				stat[2] *= 2;
				cout << "* 공격력이 2배 상승했습니다." << endl;
				cout << "현재 공격력: " << stat[2] << endl;
				break;

			case 4:
				stat[3] *= 2;
				cout << "* 방어력이 2배 증가했습니다." << endl;
				cout << "현재 방어력 :" << stat[3] << endl;
				break;

			case 5:
				cout << "HP: " << stat[0] << " " << "MP: " << stat[1] << " " << "공격력: " << stat[2] << " " << "방어력: " << stat[3] << endl;
				break;

			case 0:
				cout << "게임을 시작합니다!" << endl;
				IsGameStart = true;
				break;

			default:
				cout << "올바르지 않은 접근입니다." << endl;
				break;
		}

		if (IsGameStart)
		{
			break;
		}
	}
}

void Dungeon(Player* player, string name, string jobName)
{
	cout << "* 던전으로 이동합니다." << endl;

	Monster monster("슬라임", 30, 20, 10, "슬라임의 끈적한 젤리", 10);

	cout << endl;
	cout << "[ 전투 시작! ]" << " " << name << "(" << jobName << ")" << "VS" << monster.getName() << endl;
	cout << endl;

	while (player->getHP() > 0 && monster.getHP() > 0)
	{
		cout << "--- 플레이어 턴 ---" << endl;
		cout << endl;

		player->attack(&monster);

		if (monster.getHP() <= 0)
		{
			cout << endl;
			cout << "★ 전투 승리!" << endl;

			Item droppedItem;
			droppedItem.name = monster.getDropItemName();
			droppedItem.price = monster.getDropItemPrice();

			inventory.push_back(droppedItem);

			cout << endl;
			cout << "->" << " " << monster.getDropItemName() << " " << "획득!" << endl;
			cout << "인벤토리에 저장되었습니다." << endl;
			break;
		}

		cout << "--- 몬스터 턴 ---" << endl;
		cout << endl;

		monster.attack(player);

		if (player->getHP() <= 0)
		{
			cout << endl;
			cout << "★ 전투 패배..." << endl;
			break;
		}
	}

}


void AlchemyWorkshop(Player* player, string name, string jobName)
{
	int choice = 0;
	string PotionName;
	string Ingredient;

	cout << "=== 포션 제작소 ===" << endl;
	cout << "1. 전체 레시피 보기" << endl;
	cout << "2. 포션 이름으로 검색" << endl;
	cout << "3. 재료로 검색" << endl;
	cout << "0. 돌아가기" << endl;
	cout << " " << endl;

	cout << "선택: ";
	cin >> choice;

	switch (choice)
	{
		case 1:
			ShowAllRecipes();
			break;

		case 2:
			cout << "검색할 포션 이름: ";
			cin >> PotionName;

			SearchByName(PotionName);

			break;

		case 3:
			cout << "검색할 재료 이름: ";
			cin >> Ingredient;

			SearchByIngredient(Ingredient);

			break;

		case 0:
			return;

		default:
			cout << "올바르지 않은 선택지입니다." << endl;
			break;
	}
}

void ShowAllRecipes()
{
	cout << endl;

	cout << "HP 포션" << endl;
	cout << "재료: 허브 x1, 맑은물 x1" << endl;

	cout << endl;

	cout << "MP 포션" << endl;
	cout << "재료: 베리 x1, 맑은물 x1" << endl;

	cout << endl;

	cout << "스태미나 포션" << endl;
	cout << "재료: 허브 x1, 베리 x1" << endl;

	cout << endl;
}

void SearchByName(string PotionName)
{
	if (PotionName == "HP포션")
	{
		cout << "-> HP포션: 허브 x1, 맑은물 x1" << endl;
	}
	else if (PotionName == "MP포션")
	{
		cout << "-> MP포션: 베리 x1, 맑은물 x1" << endl;
	}
	else if (PotionName == "스태미나포션")
	{
		cout << "-> 스태미나포션: 허브 x1, 베리 x1" << endl;
	}
	else
	{
		cout << "요청하신 포션을 찾을 수 없습니다." << endl;
	}
}

void SearchByIngredient(string Ingredient)
{
	if (Ingredient == "허브")
	{
		cout << "-> HP포션: 허브 x1, 맑은물 x1" << endl;
		cout << "-> 스태미나포션: 허브 x1, 베리 x1" << endl;
		cout << endl;
		cout << "총 2개의 레시피를 찾았습니다." << endl;
	}
	else if (Ingredient == "베리")
	{
		cout << "-> MP포션: 베리 x1, 맑은물 x1" << endl;
		cout << "-> 스태미나포션: 허브 x1, 베리 x1" << endl;
		cout << endl;
		cout << "총 2개의 레시피를 찾았습니다." << endl;
	}
	else if (Ingredient == "맑은물")
	{
		cout << "-> HP포션: 허브 x1, 맑은물 x1" << endl;
		cout << "-> MP포션: 베리 x1, 맑은물 x1" << endl;
		cout << endl;
		cout << "총 2개의 레시피를 찾았습니다." << endl;
	}
	else
	{
		cout << "요청하신 재료를 찾을 수 없습니다." << endl;
	}
}