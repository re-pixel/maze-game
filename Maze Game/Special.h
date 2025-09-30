#pragma once
class Special
{
	int movesLeft;
public:
	virtual void activate();
	virtual bool isActive();
	virtual ~Special() = default;
};