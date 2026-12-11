#include "ShuffleCardAction.h"

#include "Grid.h"
#include "Card.h"
#include "Output.h"

#include <cstdlib> // rand

ShuffleCardAction::ShuffleCardAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

ShuffleCardAction::~ShuffleCardAction()
{
}

void ShuffleCardAction::ReadActionParameters()
{
	// This action has no parameters to read
}

void ShuffleCardAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();

	// 1- There must be a selected card
	Card* pCard = pGrid->GetSelectedCard();
	if (pCard == NULL)
	{
		pGrid->PrintErrorMessage("Error: No card is selected! Select a card first. Click to continue ...");
		return;
	}

	// 2- Count the cells that are empty AND valid for this card
	int totalCells = NumVerticalCells * NumHorizontalCells;
	int validCount = 0;

	for (int cellNum = 1; cellNum <= totalCells; cellNum++)
	{
		CellPosition pos(cellNum);
		if (pGrid->GetCardAtCell(pos) == NULL && pCard->IsValidPosition(pos))
			validCount++;
	}

	if (validCount == 0)
	{
		pGrid->PrintErrorMessage("Error: There is no valid empty cell for this card! Click to continue ...");
		return;
	}

	int chosenIndex = rand() % validCount;
	CellPosition newPosition;

	for (int cellNum = 1; cellNum <= totalCells; cellNum++)
	{
		CellPosition pos(cellNum);
		if (pGrid->GetCardAtCell(pos) == NULL && pCard->IsValidPosition(pos))
		{
			if (chosenIndex == 0)
			{
				newPosition = pos;
				break;
			}
			chosenIndex--;
		}
	}

	
	CellPosition oldPosition = pCard->GetPosition();
	Card* pMovedCard = pCard->CloneTo(newPosition);

	pGrid->SetSelectedCard(NULL);              
	pGrid->RemoveCardFromCell(oldPosition);    
	delete pCard;                             

	pGrid->AddCardToCell(pMovedCard);          
	pGrid->SetSelectedCard(pMovedCard);        

	pGrid->GetOutput()->PrintMessage("Card shuffled");
}