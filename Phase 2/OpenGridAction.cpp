#include "OpenGridAction.h"
#include "Grid.h"
#include "Card.h"
#include "CellPosition.h"
#include "Input.h"
#include "Output.h"
#include "Card_LDR.h"
#include "Card_SNK.h"
#include "Card_CEL.h"
#include "Card_CRD.h"
#include "Card_MOV.h"
#include "Card_DIC.h"
#include "Card_BNS.h"
#include "Card_KNG.h"
#include "Card_QUN.h"
#include "Card_ROK.h"
#include "Card_NYT.h"
#include <fstream>

OpenGridAction::OpenGridAction(ApplicationManager* pApp)
    : Action(pApp)
{
}

OpenGridAction::~OpenGridAction()
{
}

void OpenGridAction::ReadActionParameters()
{
    Grid* pGrid = pManager->GetGrid();

    pGrid->GetOutput()->PrintMessage(
        "Enter the filename to open (example: board.txt):");

    filename = pGrid->GetInput()->GetString(pGrid->GetOutput());
}

void OpenGridAction::Execute()
{
    ReadActionParameters();

    if (filename.empty())
    {
        pManager->GetGrid()->PrintErrorMessage("Error: Enter a filename!");
        return;
    }

    ifstream inFile(filename.c_str());

    if (!inFile.is_open())
    {
        pManager->GetGrid()->PrintErrorMessage("Error: Could not open the file!");
        return;
    }

    int cardCount;
    inFile >> cardCount;

    if (!inFile || cardCount < 0)
    {
        pManager->GetGrid()->PrintErrorMessage("Error: Invalid save file!");
        return;
    }

    Grid* pGrid = pManager->GetGrid();

  
    pGrid->SetSelectedCard(NULL);
    pGrid->SetClipboard(NULL);

    for (int cellNum = 1;
        cellNum <= NumVerticalCells * NumHorizontalCells;
        cellNum++)
    {
        CellPosition pos(cellNum);
        Card* oldCard = pGrid->GetCardAtCell(pos);

        if (oldCard != NULL)
        {
            pGrid->RemoveCardFromCell(pos);
            delete oldCard;
        }
    }

    for (int i = 0; i < cardCount; i++)
    {
        streampos recordStart = inFile.tellg();

        int id;
        int cellNum;
        string code;

        inFile >> id >> code >> cellNum;

        if (!inFile)
        {
            pGrid->PrintErrorMessage("Error: Invalid card data in save file!");
            return;
        }

        inFile.seekg(recordStart);

        CellPosition pos(cellNum);
        Card* pCard = NULL;

        if (code == "LDR")
            pCard = new Card_LDR(pos);
        else if (code == "SNK")
            pCard = new Card_SNK(pos);
        else if (code == "CEL")
            pCard = new Card_CEL(pos);
        else if (code == "CRD")
            pCard = new Card_CRD(pos);
        else if (code == "MOV")
            pCard = new Card_MOV(pos);
        else if (code == "DIC")
            pCard = new Card_DIC(pos);
        else if (code == "BNS")
            pCard = new Card_BNS(pos);
        else if (code == "KNG")
        {
            if (pGrid->CountKings() >= 2)
            {
                getline(inFile, code);
                continue;
            }
            pCard = new Card_KNG(pos);
        }
        else if (code == "QUN")
            pCard = new Card_QUN(pos);
        else if (code == "ROK")
            pCard = new Card_ROK(pos);
        else if (code == "NYT")
            pCard = new Card_NYT(pos);

        if (pCard == NULL)
        {
            pGrid->PrintErrorMessage("Error: This card type is not supported yet!");
            return;
        }

        pCard->Load(inFile);

        if (!inFile || !pGrid->AddCardToCell(pCard))
        {
            delete pCard;
            pGrid->PrintErrorMessage("Error: Could not load this card!");
            return;
        }
    }

    inFile.close();
    pGrid->UpdateInterface();
    pGrid->GetOutput()->PrintMessage("Grid opened.");
}