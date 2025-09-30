#pragma once
#include "Special.h"

class FogOfWar : public Special {
	int movesLeft;
public:
	void activate() override;
	bool isActive() override;
};

