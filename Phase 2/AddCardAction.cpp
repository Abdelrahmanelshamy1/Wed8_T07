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
	// Initializes the pManager pointer of Action with the passed pointer
}

AddCardAction::~AddCardAction()
{
}

void AddCardAction::ReadActionParameters()
{
	// 1- Get a Pointer to the Input / Output Interfaces
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();

	// 2- Read the "cardCode" parameter and set its data member
	pOutput->PrintMessage("Enter the card code: ");
	cardCode = pInput->GetString(pOutput); // Sets the cardCode data member with the entered

	// 3- Read the "cardPosition" parameter (its cell position) and set its data member
	pOutput->PrintMessage("Click on card cell: ");
	cardPosition = pInput->GetCellClicked(); // Sets the cardPosition data member with the entered

	// Note: Reading the [ card inputs ] of this card type
	//       will be done in Execute() after dynamically allocating the card-type object
}

void AddCardAction::Execute()
{
	// 1- The first line of any Action Execution is to read its parameter first to set data members
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();

	// 2- Validate the clicked cell (a click outside the grid gives an invalid cell)
	if (!cardPosition.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: You must click on a cell inside the grid! Click to continue ...");
		return;
	}

	// 3- If condition on the "cardCode" and create the appropriate card object type
	Card* pCard = NULL; // will point to the card object type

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

	// 4- If the card code is not one of the known codes, cancel the operation
	if (pCard == NULL)
	{
		pGrid->PrintErrorMessage("Error: Invalid card code! Click to continue ...");
		return;
	}

	// 5- The cell must be empty (checked before asking for the card inputs)
	if (pGrid->GetCardAtCell(cardPosition) != NULL)
	{
		delete pCard; // the card was not added, so nothing else points to it
		pGrid->PrintErrorMessage("Error: The cell already has a card! Click to continue ...");
		return;
	}

	// 6- Check the card constraints for the clicked cell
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

	// 7- Make the card read its own card inputs (depends on the card type)
	pCard->ReadCardInputs(pGrid); // This function also sets the data members of the card

	// 8- Add the card object to its Cell
	if (!pGrid->AddCardToCell(pCard))
	{
		delete pCard;
		pGrid->PrintErrorMessage("Error: The card cannot be added to the cell! Click to continue ...");
		return;
	}
	pGrid->GetOutput()->PrintMessage("Card Added!");
}