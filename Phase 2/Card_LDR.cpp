#include "Card_LDR.h"
#include <fstream>

Card_LDR::Card_LDR(const CellPosition & pos) : NormalCard(pos) 
{
	cardCode = "LDR"; 
	rows = 1; //pos makan el card  w el default value bta3 el rows 1
}

Card* Card_LDR::CloneTo(const CellPosition& newPosition) const
{
	Card_LDR* copy = new Card_LDR(*this); //creates a copy of the current card 
	copy->position = newPosition; //moves the copy to the new cell. The original stays where it is.
	//copy gets new id aashan el copy constructor adss1 ll next ID
	return copy;
}

Card_LDR::~Card_LDR(void)
{
}

void Card_LDR::SetRows(int rows)
{
	if (rows > 0)
		this->rows = rows; //this->rows is the card's variable, while plain rows is the number passed in. 
}
void Card_LDR::ReadCardInputs(Grid * pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_LDR: Enter its number of rows ...");
	int r = pInput->GetInteger(pOutput); //reads an integer from the user and stores it in r.
	SetRows(r); //sets the card's rows variable to the number of rows entered by the user.
	//ignored law negative aw 0
	pOutput->ClearStatusBar();
	//It gets the input and output objects from the grid, asks for a number rows, stores it and clears the message.
}

void Card_LDR::Apply(Grid* pGrid, Player* pPlayer)
{
	
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Rows=" + to_string(rows) + ">" + ". Click to continue ...");

	CellPosition currentPos =
		pPlayer->GetCell()->GetCellPosition();
	//This finds where the player is: first their cell, then that cell's position (row and column).
	int newRow = currentPos.VCell() - rows;
	if (newRow < 0)
		newRow = 0;
	//Vcell howa el row num , rows counted from top fa atla3 yaani subtract el rows mn el current row
	//It finds the player's current position, subtracts the number of rows to go up, and if that goes above the top row, it sets the new row to 0.
	currentPos.SetVCell(newRow); 
	//The first line changes only the row, so the column stays the same. The second moves the player there and redraws them.
	pGrid->UpdatePlayerCell(pPlayer, currentPos);
	

}

void Card_LDR::SaveExtras(ofstream& OutFile)
{
	OutFile << " " << rows; //is the function that writes the extra data only one card type has.
}
void Card_LDR::Load(ifstream& Infile)
{
	Card::Load(Infile);
	Infile >> rows;
	//This function loads the card's data from a file. It first calls the base class's Load function to load the card's position, then reads the number of rows from the file.
}

bool Card_LDR::IsValidPosition(const CellPosition& pos) const
{ //can this card be placed in this cell? It returns true for yes and false for no.
	if (!Card::IsValidPosition(pos))
		return false;
	return pos.VCell() != 0;
}