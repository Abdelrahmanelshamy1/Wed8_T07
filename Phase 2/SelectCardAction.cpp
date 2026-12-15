#include "SelectCardAction.h"

#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"

SelectCardAction::SelectCardAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

SelectCardAction::~SelectCardAction()
{
}

void SelectCardAction::ReadActionParameters()
{
	// Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	// Keep asking until the user clicks a cell that has a card,
	// or clicks outside the grid to cancel
	while (true)
	{
		pOut->PrintMessage("Click on a card cell to select it (click outside the grid to cancel): ");
		cardPosition = pIn->GetCellClicked();

		if (!cardPosition.IsValidCell())
			return; // the user clicked outside the grid ==> cancel (cardPosition stays invalid)

		if (pGrid->GetCardAtCell(cardPosition) != NULL)
			return; // a cell that has a card is clicked

		pOut->PrintMessage("This cell has no card. Type q to quit, or press Enter to try again:");
		string answer = pIn->GetString(pOut);
		if (answer == "q" || answer == "Q")
		{
			cardPosition = CellPosition();
			return;
		}
	}
}

void SelectCardAction::Execute()
{
	// The first line of any Action Execution is to read its parameter first
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();

	// If the user cancelled, nothing is selected
	if (!cardPosition.IsValidCell())
	{
		pGrid->GetOutput()->ClearStatusBar();
		return;
	}

	// Select the card of the clicked cell
	// (this highlights it and removes the highlight of the previously selected card)
	pGrid->SetSelectedCard(pGrid->GetCardAtCell(cardPosition));

	pGrid->GetOutput()->PrintMessage("Card selected");
}