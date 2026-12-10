#pragma once
#include "Card.h"

class ChessCard : public Card
{

public:

	ChessCard(const CellPosition & pos);



	// ============ Virtual Functions ============

	virtual	color GetCellColor(); // Returns the cell background color of the card type

	///TODO: decide the parent virtual functions to override here (if any)
	void HighlightRange(Grid* pGrid, bool highlight);
	CellPosition WaitForClickInRange(Grid* pGrid);
	///TODO: Add the NEW VIRTUAL FUNCTIONS needed for Chess Cards 

	virtual bool IsInRange(const CellPosition& pos) const = 0;

	virtual ~ChessCard();
};

