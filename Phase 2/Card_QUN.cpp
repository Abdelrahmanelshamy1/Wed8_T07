#include "Card_QUN.h"

Card_QUN::Card_QUN(const CellPosition& pos) : ChessCard(pos) {
	cardCode = "QUN";
}

Card* Card_QUN::CloneTo(const CellPosition& newPosition) const {
	Card_QUN* copy = new Card_QUN(*this);
	copy->position = newPosition;
	return copy;
}

bool Card_QUN::IsInRange(const CellPosition& pos) const {
	if (!pos.IsValidCell())
		return false;

	int dRow = abs(position.VCell() - pos.VCell());
	int dCol = abs(position.HCell() - pos.HCell());

	if (position.VCell() == pos.VCell() && position.HCell() == pos.HCell())
		return false;

	return pos.VCell() == position.VCell() || pos.HCell() == position.HCell() || dRow == dCol;

}

void Card_QUN::Apply(Grid* pGrid, Player* pPlayer) {
	pGrid->PrintErrorMessage("You have reached a QUN card. Click to continue...");
	HighlightRange(pGrid, true);
	pGrid->PrintErrorMessage("Queen range highlighted. Players in range lose 25 health. Click to apply.");
	string hitList = "";
	for (int i = 1; i <= NumVerticalCells * NumHorizontalCells; i++) {
		CellPosition testpos(i);
		if (IsInRange(testpos)) {
			Player* found[MaxPlayerCount];
			int n = pGrid->GetPlayersAtCell(testpos, found);
			for (int j = 0; j < n; j++) { 
				int damagedHealth = found[j]->GetHealth() - 25;
				if (damagedHealth <= 0) {
					found[j]->Kill(pGrid);
					hitList += " P" + to_string(found[j]->GetPlayerNum()) + "(killed)";
				}
				else {
					found[j]->SetHealth(damagedHealth);
					hitList += " P" + to_string(found[j]->GetPlayerNum()) + "(-25)";
				}
			}
		}
	}
	HighlightRange(pGrid, false);
	if (hitList == "")
		pGrid->GetOutput()->PrintMessage("Queen: no player was in range.");
	else
		pGrid->GetOutput()->PrintMessage("Queen hit:" + hitList);
}

Card_QUN::~Card_QUN() {

}