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


CellPosition ChessCard::WaitForClickInRange(Grid* pGrid) {
	while (true) {
		CellPosition clicked = pGrid->GetInput()->GetCellClicked();
		if (clicked.IsValidCell() && IsInRange(clicked)) {
			return clicked;
		}
		else {
			pGrid->GetOutput()->PrintMessage("Click a Highlighted Cell.");
		}
	}
}
