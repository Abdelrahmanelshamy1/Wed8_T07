#pragma once
#include "Card.h"

class ChessCard : public Card
{

public:

	ChessCard(const CellPosition & pos);

	virtual	color GetCellColor(); 

	void HighlightRange(Grid* pGrid, bool highlight);
	CellPosition WaitForClickInRange(Grid* pGrid);

	virtual bool IsInRange(const CellPosition& pos) const = 0;

	virtual ~ChessCard();
};

