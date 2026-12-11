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

AddCardAction::AddCardAction(ApplicationManager *pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

AddCardAction::~AddCardAction()
{
}

void AddCardAction::ReadActionParameters() 
{


	///TODO: Make the needed validations on the read inputs below


	// 1- Get a Pointer to the Input / Output Interfaces
	Input * pInput = pManager->GetGrid()->GetInput();
	Output * pOutput = pManager->GetGrid()->GetOutput();
	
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

	
	///TODO: Make the needed validations on the read inputs below


	// 1- The first line of any Action Execution is to read its parameter first to set data members
	ReadActionParameters(); 

	Grid* pGrid = pManager->GetGrid();
	
	// 2- If condition on the "cardCode" and create the appropriate card object type
	if (!cardPosition.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: You must click on a cell inside the grid! Click to continue...");
	}

	Card * pCard = NULL; // will point to the card object type
	
	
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


	// 3- If pCard is correctly set in the if-condition case (i.e. if pCard is pointing to an object -- NOT NULL)
	if (pCard)
	{
		// A- We get a pointer to the Game from the ApplicationManager
		Grid* pGrid = pManager->GetGrid();

		// B- Make the "pCard" reads its own card inputs: ReadCardInputs(), 
		//    It is virtual and depends on the card type
		pCard->ReadCardInputs(pGrid); // This function also sets the data members of the card

		// C- Add the card object to its Cell
		bool added = pGrid->AddCardToCell(pCard);

		// D- if the Card cannot be added in the Cell, Print the appropriate error message on statusbar
		if (!added)
		{
			// Print an appropriate message
			pGrid->PrintErrorMessage("Error: The card cannot be added to the cell! Click to continue ...");
		}
		
	}

	// Here, the card is created and added to its Cell, so we finished executing the AddCardAction

}
