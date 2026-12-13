#pragma once
#include "ChessCard.h"
class Card_QUN :
    public ChessCard
{
public:
	Card_QUN(const CellPosition& pos);

	virtual Card* CloneTo(const CellPosition& newPosition) const override;

	virtual bool IsInRange(const CellPosition& pos) const override;

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual ~Card_QUN();
};

