#include "Card_CEL.h"
#include "Grid.h"
#include "Player.h"
#include "Cell.h"
#include "Input.h"
#include "Output.h"
#include <fstream>


Card_CEL::Card_CEL(const CellPosition& pos)
    : NormalCard(pos)
{
    cardCode = "CEL";
}

Card* Card_CEL::CloneTo(const CellPosition& newPosition) const
{
    Card_CEL* copy = new Card_CEL(*this);
    copy->position = newPosition;
    return copy;
}

Card_CEL::~Card_CEL(void)
{
}
void Card_CEL::ReadCardInputs(Grid* pGrid)
{
    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();

    pOutput->PrintMessage("New Card_CEL: Click destination cell");

    CellPosition dest;

    do
    {
        dest = pInput->GetCellClicked();

        if (!dest.IsValidCell() || dest.GetCellNum() == position.GetCellNum())
        {
            pOutput->PrintMessage(
                "Invalid destination. Click another cell inside the grid."
            );
        }

    } while (!dest.IsValidCell() || dest.GetCellNum() == position.GetCellNum());

    destinationCell = dest;

    pOutput->ClearStatusBar();
}

void Card_CEL::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached a card: <CEL, Destination=" +
        to_string(destinationCell.GetCellNum()) + ">. Click to continue ...");

    pGrid->UpdatePlayerCell(pPlayer, destinationCell);
}
void Card_CEL::SaveExtras(ofstream& OutFile)
{
    OutFile << " " << destinationCell.GetCellNum();
}

void Card_CEL::Load(ifstream& Infile)
{
    Card::Load(Infile);

    int destinationNum;
    Infile >> destinationNum;
    destinationCell = CellPosition(destinationNum);
}

bool Card_CEL::IsValidPosition(const CellPosition& pos) const
{
    if (!Card::IsValidPosition(pos))
        return false;
    return pos.GetCellNum() != destinationCell.GetCellNum();
}
