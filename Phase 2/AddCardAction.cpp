#include "AddCardAction.h"

#include "Input.h"
#include "Output.h"
#include "Card_LDR.h"
#include "Card_SNK.h"
#include "Card_CEL.h"
#include "Card_CRD.h"
#include "Card_MOV.h"
#include "Card_NYT.h"
#include "Card_BNS.h"
#include "Card_DIC.h"
#include "Card_ROK.h"
#include "Card_KNG.h"
#include "Card_QUN.h"


AddCardAction::AddCardAction(ApplicationManager* pApp) : Action(pApp)
{
}

AddCardAction::~AddCardAction()
{
}

void AddCardAction::ReadActionParameters()
{
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();

	pOutput->PrintMessage("Enter the card code: ");
	cardCode = pInput->GetString(pOutput); 


	pOutput->PrintMessage("Click on card cell: ");
	cardPosition = pInput->GetCellClicked();

}

void AddCardAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();

	if (!cardPosition.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: You must click on a cell inside the grid! Click to continue ...");
		return;
	}

	Card* pCard = NULL; 

	if (cardCode == "LDR")
		pCard = new Card_LDR(cardPosition);
	else if (cardCode == "SNK")
		pCard = new Card_SNK(cardPosition);
	else if (cardCode == "CEL")
		pCard = new Card_CEL(cardPosition);
	else if (cardCode == "NYT")
		pCard = new Card_NYT(cardPosition);
	else if (cardCode == "BNS")
		pCard = new Card_BNS(cardPosition);
	else if (cardCode == "DIC")
		pCard = new Card_DIC(cardPosition);
	else if (cardCode == "ROK")
		pCard = new Card_ROK(cardPosition);
	else if (cardCode == "KNG")
		pCard = new Card_KNG(cardPosition);
	else if (cardCode == "QUN")
		pCard = new Card_QUN(cardPosition);
	else if (cardCode == "CRD")
		pCard = new Card_CRD(cardPosition);
	else if (cardCode == "MOV")
		pCard = new Card_MOV(cardPosition);

	if (pCard == NULL)
	{
		pGrid->PrintErrorMessage("Error: Invalid card code! Click to continue ...");
		return;
	}

	if (pGrid->GetCardAtCell(cardPosition) != NULL)
	{
		delete pCard; 
		pGrid->PrintErrorMessage("Error: The cell already has a card! Click to continue ...");
		return;
	}

	if (!pCard->IsValidPosition(cardPosition))
	{
		delete pCard;
		pGrid->PrintErrorMessage("Error: This card cannot be placed in this cell! Click to continue ...");
		return;
	}

	if (pCard->GetCardCode() == "KNG" && pGrid->CountKings() >= 2)
	{
		delete pCard;
		pGrid->PrintErrorMessage("Error: The grid cannot have more than two kings! Click to continue ...");
		return;
	}

	pCard->ReadCardInputs(pGrid); 

	if (!pGrid->AddCardToCell(pCard))
	{
		delete pCard;
		pGrid->PrintErrorMessage("Error: The card cannot be added to the cell! Click to continue ...");
		return;
	}
	pGrid->GetOutput()->PrintMessage("Card Added!");
}