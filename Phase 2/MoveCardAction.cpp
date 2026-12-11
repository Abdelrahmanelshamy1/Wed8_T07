#include "MoveCardAction.h"

#include "Grid.h"
#include "Card.h"
#include "Input.h"
#include "Output.h"

MoveCardAction::MoveCardAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

MoveCardAction::~MoveCardAction()
{
}

void MoveCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();

	pGrid->GetOutput()->PrintMessage("Click on the destination cell: ");
	destination = pGrid->GetInput()->GetCellClicked();
}

void MoveCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();

	Card* pCard = pGrid->GetSelectedCard();
	if (pCard == NULL)
	{
		pGrid->PrintErrorMessage("Error: No card is selected! Select a card first. Click to continue ...");
		return;
	}

	ReadActionParameters();

	if (!destination.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: You must click on a cell inside the grid! Click to continue ...");
		return;
	}

	if (pGrid->GetCardAtCell(destination) != NULL)
	{
		pGrid->PrintErrorMessage("Error: The destination cell already has a card! Click to continue ...");
		return;
	}

	if (!pCard->IsValidPosition(destination))
	{
		pGrid->PrintErrorMessage("Error: This card cannot be placed in that cell! Click to continue ...");
		return;
	}


	CellPosition oldPosition = pCard->GetPosition();
	Card* pMovedCard = pCard->CloneTo(destination);

	pGrid->SetSelectedCard(NULL);              
	pGrid->RemoveCardFromCell(oldPosition);    
	delete pCard;                              

	pGrid->AddCardToCell(pMovedCard);        
	pGrid->SetSelectedCard(pMovedCard);    

	pGrid->GetOutput()->PrintMessage("Card moved");
}