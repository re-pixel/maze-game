#pragma once
#include "Enums.h"
#include <iostream>


class Item {
protected:
	ItemType itemType;
	int movesLeft;
public:
	Item(ItemType type) : itemType(type), movesLeft(0) {}

	virtual ~Item() = default;
	virtual ItemType getItemType() const = 0;
	
	virtual void activate() {
		movesLeft = 4;
	}
	bool isActive() const{
		return movesLeft > 0;
	}
	void deactivate() {
		movesLeft = 0;
	}
	void decreaseMoves() {
		if (movesLeft > 0) {
			movesLeft--;
			if (movesLeft == 0) {
				std::cout << "Item deactivated after 3 moves.\n";
			}
		}
	}
	int getMovesLeft() const {
		return movesLeft;
	}
};

class Sword : public Item {
public:
	Sword() : Item(ItemType::SWORD) {}

	ItemType getItemType() const override {
		return ItemType::SWORD;
	}

	void activate() override {
		Item::activate();
		std::cout << "Sword activated! You can attack the Minotaur for 3 moves.\n";
	}

};

class Shield : public Item {
public:
	Shield() : Item(ItemType::SHIELD) {}

	ItemType getItemType() const override {
		return ItemType::SHIELD;
	}

	void activate() override {
		Item::activate();
		std::cout << "Shield activated! You can defend against the Minotaur for 3 moves.\n";
	}

};

class Hammer : public Item {
public:
	Hammer() : Item(ItemType::HAMMER) {}

	ItemType getItemType() const override {
		return ItemType::HAMMER;
	}

	void activate() override {
		Item::activate();
		std::cout << "Hammer activated! You can break walls for 3 moves.\n";
	}
};

class FogOfWar : public Item {
public:
	FogOfWar() : Item(ItemType::FOG_OF_WAR) {}

	ItemType getItemType() const override {
		return ItemType::FOG_OF_WAR;
	}

	void activate() override {
		Item::activate();
		std::cout << "Fog of War activated! You cant see the entire maze for 3 moves.\n";
	}
};