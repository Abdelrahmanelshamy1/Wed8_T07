#pragma once
#include "NormalCard.h"
class Card_CEL : public NormalCard
{
	CellPosition destinationCell;

public:
	Card_CEL(const CellPosition& pos);

	virtual void ReadCardInputs(Grid* pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual ~Card_CEL();
};