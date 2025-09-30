#pragma once
#include "Special.h"

class Hammer : public Special {
	int movesLeft;
public:
	void activate() override;
	bool isActive() override;
};
