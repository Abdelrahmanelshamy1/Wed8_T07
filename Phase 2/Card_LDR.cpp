#include "Card_LDR.h"
#include <fstream>

Card_LDR::Card_LDR(const CellPosition & pos) : NormalCard(pos) 
{
	cardCode = "LDR"; 
	rows = 1;
}

Card* Card_LDR::CloneTo(const CellPosition& newPosition) const
{
	Card_LDR* copy = new Card_LDR(*this);
	copy->position = newPosition;
	return copy;
}

Card_LDR::~Card_LDR(void)
{
}

void Card_LDR::SetRows(int rows)
{
	if (rows>0)
	this->rows = rows;
}

void Card_LDR::ReadCardInputs(Grid * pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_LDR: Enter its number of rows ...");
	int r = pInput->GetInteger(pOutput);
	SetRows(r); 

	pOutput->ClearStatusBar();

}

void Card_LDR::Apply(Grid* pGrid, Player* pPlayer)
{
	
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Rows=" + to_string(rows) + ">" + ". Click to continue ...");

	CellPosition currentPos =
		pPlayer->GetCell()->GetCellPosition();

	int newRow = currentPos.VCell() - rows;
	if (newRow < 0)
		newRow = 0;

	currentPos.SetVCell(newRow); 

	pGrid->UpdatePlayerCell(pPlayer, currentPos);

}

void Card_LDR::SaveExtras(ofstream& OutFile)
{
	OutFile << " " << rows;
}
void Card_LDR::Load(ifstream& Infile)
{
	Card::Load(Infile);
	Infile >> rows;
}

bool Card_LDR::IsValidPosition(const CellPosition& pos) const
{
	if (!Card::IsValidPosition(pos))
		return false;
	return pos.VCell() != 0;
}