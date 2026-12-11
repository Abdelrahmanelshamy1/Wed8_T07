#include "DeleteCardAction.h"
#include "Grid.h"
#include "Output.h"
#include "Card.h"

DeleteCardAction::DeleteCardAction(ApplicationManager* pApp) : Action(pApp)
{
}
DeleteCardAction::~DeleteCardAction()
{
}
void DeleteCardAction::ReadActionParameters()
{
}
void DeleteCardAction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	Card* pCard = pGrid->GetSelectedCard();
	if (pCard == NULL)
	{
		pGrid->PrintErrorMessage("Error: No card is selected! Select a card first. Click to continue...");
		return;
	}
	CellPosition cardPosition = pCard->GetPosition();
	pGrid->SetSelectedCard(NULL);
	pGrid->RemoveCardFromCell(cardPosition);
	delete pCard;
	pGrid->GetOutput()->PrintMessage("Card deleted");
}