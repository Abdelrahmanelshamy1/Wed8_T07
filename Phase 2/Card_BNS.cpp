
#include "Card_BNS.h"
#include "Grid.h"
#include "Player.h"
#include "Input.h"
#include "Output.h"
#include <fstream>

Card_BNS::Card_BNS(const CellPosition& pos) : NormalCard(pos)
{
    cardCode = "BNS";
    givesLives = true;
    amount = 0;
}

Card_BNS::~Card_BNS()
{
}

void Card_BNS::ReadCardInputs(Grid* pGrid)
{
    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();
    string choice;

    while (true)
    {
        pOutput->PrintMessage("BNS: Enter L for lives or H for health.");
        choice = pInput->GetString(pOutput);
        if (choice == "L" || choice == "l" || choice == "H" || choice == "h")
            break;
    }

    givesLives = (choice == "L" || choice == "l");

    int maximum = givesLives ? 3 : 100; //lives 3 , health 100
    while (true)
    {
        pOutput->PrintMessage(givesLives ?
            "BNS: Enter bonus lives (0 to 3):" :
            "BNS: Enter bonus health (0 to 100):");
        amount = pInput->GetInteger(pOutput);
        if (amount >= 0 && amount <= maximum) //num lazem men 0 ll max
            break;
        pOutput->PrintMessage("Invalid amount. Enter a value within the allowed range.");
    }

    pOutput->ClearStatusBar();
}

void Card_BNS::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached a card: <BNS, " +
        string(givesLives ? "Lives" : "Health") + ", " + to_string(amount) + ">. Click to continue ...");
    if (givesLives)
    {
        // zawed el amount aala el lives betaat el player 
        pPlayer->SetLives(pPlayer->GetLives() + amount);
        pGrid->GetOutput()->PrintMessage("BNS: Bonus lives applied (maximum 3). Click to continue.");
    }
    else
    {
		//hayzawed el amount aala el health betaat el player
        pPlayer->SetHealth(pPlayer->GetHealth() + amount);
        pGrid->GetOutput()->PrintMessage("BNS: Bonus health applied (maximum 100). Click to continue.");
    }

    int x, y;
	// Wait for a click to continue
    //code ignores aslan x w y and clears msg
    pGrid->GetInput()->GetPointClicked(x, y);
    pGrid->GetOutput()->ClearStatusBar();
}
Card* Card_BNS::CloneTo(const CellPosition& newPosition) const
{
    Card_BNS* copy = new Card_BNS(*this);
    copy->position = newPosition;
    return copy;
}

void Card_BNS::SaveExtras(ofstream& OutFile)
{
    OutFile << " " << (givesLives ? 1 : 0) << " " << amount;
}

void Card_BNS::Load(ifstream& Infile)
{
    Card::Load(Infile);
    int l;
    Infile >> l >> amount;
    givesLives = (l == 1);
}