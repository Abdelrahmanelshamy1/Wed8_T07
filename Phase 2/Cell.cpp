#include "Cell.h"

#include "Grid.h"
#include "Card.h"
#include "Player.h"

Cell::Cell(const CellPosition & pos) : position(pos)
{
	pCard = NULL;
	highlighted = false;
}

Cell::Cell(int v, int h) : position(v, h)
{
	pCard = NULL;
	highlighted = false;
}

CellPosition Cell::GetCellPosition() const
{
	return position;
}

bool Cell::SetCard(Card * pGObj)
{
	if (pGObj!= NULL && pCard != NULL) 
		return false; 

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


void Cell::Draw(Output* pOutput) const
{
	if (GetCard()) 
		pCard->Draw(pOutput, highlighted); 

	else 
		pOutput->DrawCell(position, "", highlighted);
}

