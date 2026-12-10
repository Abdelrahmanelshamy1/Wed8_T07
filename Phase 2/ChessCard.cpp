#include "ChessCard.h"
#include "Grid.h"

ChessCard::ChessCard(const CellPosition & pos) : Card(pos)
{
}


ChessCard::~ChessCard()
{
}

color ChessCard::GetCellColor()
{
	return UI.CellColor_HasChessCard;
}

void ChessCard::HighlightRange(Grid* pGrid, bool highlight) {
	for (int i = 1; i < 100; i++) {
		CellPosition pos(i);
		if (IsInRange(pos)) {
			pGrid->SetCellHighlight(pos, highlight);
		}
	}
}