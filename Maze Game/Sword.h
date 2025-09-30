#pragma once
#include "Special.h"

class Sword : public Special {
	int movesLeft;
public:
	void activate() override;
	bool isActive() override;
};
