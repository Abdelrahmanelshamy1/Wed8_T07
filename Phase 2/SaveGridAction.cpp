#include "SaveGridAction.h"
#include "Grid.h"
#include "Card.h"
#include "Input.h"
#include "Output.h"
#include "CellPosition.h"
#include <fstream>

SaveGridAction::SaveGridAction(ApplicationManager* pApp)
    : Action(pApp)
{
}

SaveGridAction::~SaveGridAction()
{
}

void SaveGridAction::ReadActionParameters()
{
    Grid* pGrid = pManager->GetGrid();

    pGrid->GetOutput()->PrintMessage(
        "Enter a filename to save (example: board.txt):");

    filename = pGrid->GetInput()->GetString(pGrid->GetOutput());
}

void SaveGridAction::Execute()
{
    ReadActionParameters();

    if (filename.empty())
    {
        pManager->GetGrid()->PrintErrorMessage("Error: Enter a filename!");
        return;
    }

    ofstream outFile(filename.c_str());

    if (!outFile.is_open())
    {
        pManager->GetGrid()->PrintErrorMessage("Error: Could not create the file!");
        return;
    }

    Grid* pGrid = pManager->GetGrid();

    outFile << pGrid->CountCards() << endl;
    pGrid->SaveAll(outFile);

    outFile.close();

    outFile.close();

    pGrid->GetOutput()->PrintMessage("Grid saved.");
}