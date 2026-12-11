#pragma once

#include "ChessCard.h"

class Card_ROK : public ChessCard
{
public:
	Card_ROK(const CellPosition& pos); // A Constructor

	virtual Card* CloneTo(const CellPosition& newPosition) const override; // Makes a copy of the card at a new position (used by Copy/Paste)

	virtual bool IsInRange(const CellPosition& pos) const override; // Checks if a cell is inside the Rook's range (same row or same column)

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Applies the effect of the Rook card

	virtual ~Card_ROK(); // A Virtual Destructor
};