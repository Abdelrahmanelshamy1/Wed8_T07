#include "PasteCardAction.h"
#include "Grid.h"
#include "Card.h"
#include "Input.h"
#include "Output.h"

PasteCardAction::PasteCardAction(ApplicationManager* pApp) : Action(pApp)
{
}
PasteCardAction::~PasteCardAction()
{
}
void PasteCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();

	pGrid->GetOutput()->PrintMessage("Click an empty cell to paste the card:");
	pastePosition = pGrid->GetInput()->GetCellClicked();
}
void PasteCardAction::Execute()
{
    Grid* pGrid = pManager->GetGrid();

    Card* originalCard = pGrid->GetClipboard();

    if (originalCard == NULL)
    {
        pGrid->PrintErrorMessage("Error: Copy a card before using Paste!");
        return;
    }

    ReadActionParameters();

    if (!pastePosition.IsValidCell())
    {
        pGrid->PrintErrorMessage("Error: Click a cell inside the grid!");
        return;
    }


    if (!originalCard->IsValidPosition(pastePosition))
    {
        pGrid->PrintErrorMessage("Error: This card cannot be placed in that cell!");
        return;
    }

    if (originalCard->GetCardCode() == "KNG" && pGrid->CountKings() >= 2)
    {
        pGrid->PrintErrorMessage("Error: The grid cannot have more than two kings!");
        return;
    }

    Card* copiedCard = originalCard->CloneTo(pastePosition);

    if (!pGrid->AddCardToCell(copiedCard))
    {
        delete copiedCard;
        pGrid->PrintErrorMessage("Error: That cell is occupied!");
        return;
    }

    pGrid->UpdateInterface();
    pGrid->GetOutput()->PrintMessage("Card pasted.");
}