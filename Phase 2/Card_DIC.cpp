#include "Card_DIC.h"
#include "Grid.h"
#include "Player.h"
#include "Input.h"
#include "Output.h"
#include <fstream>

Card_DIC::Card_DIC(const CellPosition& pos) : NormalCard(pos)
{
    cardCode = "DIC";
    extraRoll = true;
    //true means extra roll, false means skip. It starts as extra roll.
}

Card_DIC::~Card_DIC()
{
}

void Card_DIC::ReadCardInputs(Grid* pGrid)
{
    Input* pInput = pGrid->GetInput();
    Output* pOutput = pGrid->GetOutput();
    string choice;

    while (true)
    {
        pOutput->PrintMessage("DIC: Enter E for an extra roll or S to skip the next roll.");
        choice = pInput->GetString(pOutput);
        if (choice == "E" || choice == "e" || choice == "S" || choice == "s")
            break;
        pOutput->PrintMessage("Invalid choice. Enter E or S.");
    }

    extraRoll = (choice == "E" || choice == "e");
    pOutput->ClearStatusBar();
}

void Card_DIC::Apply(Grid* pGrid, Player* pPlayer)
{
    //It doesn't move the player, it only changes what happens with their rolls.
    pGrid->PrintErrorMessage("You have reached a card: <DIC, " +
        string(extraRoll ? "Extra roll" : "Skip next roll") + ">. Click to continue ...");
    if (extraRoll)
    {
        pPlayer->SetExtraRoll(true);
        pGrid->GetOutput()->PrintMessage("DIC: You earned an extra roll on this turn.");
    }
    else
    {
        pPlayer->SetSkipNextRoll(true);
        pGrid->GetOutput()->PrintMessage("DIC: Your next roll will be skipped.");
    }
}
Card* Card_DIC::CloneTo(const CellPosition& newPosition) const
{
    Card_DIC* copy = new Card_DIC(*this);
    copy->position = newPosition;
    return copy;
}

void Card_DIC::SaveExtras(ofstream& OutFile)
{
    OutFile << " " << (extraRoll ? 1 : 0);
}

void Card_DIC::Load(ifstream& Infile)
{
    Card::Load(Infile);
    int e;
    Infile >> e;
    extraRoll = (e == 1);
}