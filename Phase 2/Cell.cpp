#include "Cell.h"

#include "Grid.h"
#include "Card.h"
#include "Player.h"

Cell::Cell(const CellPosition & pos) : position(pos)
{
	// initializes the data members (position & pCard)
	pCard = NULL;
	highlighted = false;
}

Cell::Cell(int v, int h) : position(v, h)
{
	// initializes the data members (position & pCard)
	pCard = NULL;
	highlighted = false;
}


// ======= Setters and Getters Functions ======= 


CellPosition Cell::GetCellPosition() const
{
	return position;
}

bool Cell::SetCard(Card * pGObj)
{
	if (pGObj!= NULL && pCard != NULL) // already contains one
		return false; // do NOT add it and return false

	pCard = pGObj;
	return true;
}

Card * Cell::GetCard() const
{
	return pCard;
}
void Cell::SetHighlight(bool isHighlighted)
{
	highlighted = isHighlighted;
}

// ======= Drawing Functions ======= 

void Cell::Draw(Output* pOutput) const
{
	// Checks if there is a Card on the cell
	if (GetCard()) // Means if not NULL
		pCard->Draw(pOutput, highlighted); // Draw the cell with a card then

	else // If Card pointer is NULL (no card)
		pOutput->DrawCell(position, "", highlighted); // draw empty cell (no card -1)
}

