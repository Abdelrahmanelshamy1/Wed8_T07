#include "Card_KNG.h"

Card_KNG::Card_KNG(const CellPosition& pos) : ChessCard(pos) { 
	cardCode = "KNG";
}

Card_KNG::~Card_KNG() {

}

Card* Card_KNG::CloneTo(const CellPosition& newPosition) const  {
	Card_KNG* copy = new Card_KNG(*this);
	copy->position = newPosition;
	return copy;
}

bool Card_KNG::IsInRange(const CellPosition& pos) const  {
	int dRow = abs( position.VCell() - pos.VCell());
	int dCol = abs( position.HCell() - pos.HCell());
	if (dRow == 0 && dCol == 0) return false;
	return dRow <= 1 && dCol <= 1;
}

void Card_KNG::Apply(Grid* pGrid, Player* pPlayer) {
	pGrid->PrintErrorMessage("You have reached a KNG card. Click to continue...");
	HighlightRange(pGrid, true);
	pGrid->PrintErrorMessage("King range highlighted. Players in range will be killed. Click to apply.");
	string killedList = "";
	for (int i = 1; i <= NumVerticalCells * NumHorizontalCells; i++) {
		CellPosition testpos(i);
		if (IsInRange(testpos)) {
			Player* found[MaxPlayerCount];
			int n = pGrid->GetPlayersAtCell(testpos, found);
			for (int j = 0; j < n; j++) {
				found[j]->Kill(pGrid);
				killedList += " P" + to_string(found[j]->GetPlayerNum());
			} 
		}
	}
	HighlightRange(pGrid, false);
	if (killedList == "")
		pGrid->GetOutput()->PrintMessage("King: no player was in range.");
	else
		pGrid->GetOutput()->PrintMessage("King killed:" + killedList);
	
}

