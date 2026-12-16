#include "Card_SNK.h"
#include "Grid.h"
#include "Player.h"
#include "Cell.h"
#include "Input.h"
#include "Output.h"
#include <fstream>

Card_SNK::Card_SNK(const CellPosition& pos)
    : NormalCard(pos)
{
    cardCode = "SNK";
    rows = 1;
}

Card* Card_SNK::CloneTo(const CellPosition& newPosition) const
{
    Card_SNK* copy = new Card_SNK(*this);
    copy->position = newPosition;
    return copy;
}

Card_SNK::~Card_SNK()
{
}

void Card_SNK::SetRows(int rows)
{
    if (rows > 0)
        this->rows = rows;
}

void Card_SNK::ReadCardInputs(Grid* pGrid)
{
    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();

    pOutput->PrintMessage("New Card_SNK: Enter its number of rows ...");

    int r = pInput->GetInteger(pOutput);

    SetRows(r);

    pOutput->ClearStatusBar();
}

void Card_SNK::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached a card: <" +cardCode +", Rows=" + to_string(rows) +">. Click to continue ...");

    CellPosition currentPos =
        pPlayer->GetCell()->GetCellPosition();

    int newRow = currentPos.VCell() + rows;
	//to calculate the new row, we add the number of rows to the current row , adding gows down because row numbers get bigger going down (row 0 fo2)
    if (newRow > NumVerticalCells - 1)
        newRow = NumVerticalCells - 1; 
    //NumVerticalCells - 1 is the bottom row, so the player can't go below it. The column stays the same.
    currentPos.SetVCell(newRow);
    pGrid->UpdatePlayerCell(pPlayer, currentPos);
    //Change the row, keep the same column, and redraw the player there.
}
void Card_SNK::SaveExtras(ofstream& OutFile)
{
    OutFile << " " << rows;
}
void Card_SNK::Load(ifstream& Infile)
{
    Card::Load(Infile);
    Infile >> rows;
}

bool Card_SNK::IsValidPosition(const CellPosition& pos) const
{
    if (!Card::IsValidPosition(pos))
        return false;
    return pos.VCell() != NumVerticalCells - 1;
}