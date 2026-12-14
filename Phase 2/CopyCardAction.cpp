#include "CopyCardAction.h"
#include "Grid.h"
#include "Card.h"
#include "Output.h"
CopyCardAction::CopyCardAction(ApplicationManager* pApp) : Action(pApp)
{
}
CopyCardAction::~CopyCardAction()
{
}
void CopyCardAction::ReadActionParameters()
{
}
void CopyCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Card* pCard = pGrid->GetSelectedCard();
	if (pCard == NULL)
	{
		pGrid->PrintErrorMessage("Error: select a card before copying!");
		return;
	}
	pGrid->SetClipboard(pCard->CloneTo(pCard->GetPosition()));	
	pGrid->GetOutput()->PrintMessage("Card copied. Choose Paste.");
}