#include "Card_NYT.h"
#include "Grid.h"
#include "Player.h"
#include "Input.h"
#include "Output.h"

#include <cstdlib>  // abs : ignore - sign so all directions are counted 

Card_NYT::Card_NYT(const CellPosition& pos) : ChessCard(pos)
{
    cardCode = "NYT";
    //no innput to read
}

Card_NYT::~Card_NYT()
{
}

bool Card_NYT::IsInRange(const CellPosition& pos) const
{
    if (!pos.IsValidCell())
        return false;

    CellPosition cardPos = GetPosition();
    //how far the clicked cell is from the card
    int verticalDistance = abs(pos.VCell() - cardPos.VCell()); //rows apart
	int horizontalDistance = abs(pos.HCell() - cardPos.HCell()); // columns apart

    // A chess knight moves two cells in one direction and one cell sideways.
    return (verticalDistance == 2 && horizontalDistance == 1) ||
        (verticalDistance == 1 && horizontalDistance == 2); 
	//L shape moves are valid, all other cells are not.
}

void Card_NYT::Apply(Grid* pGrid, Player* pPlayer)
{
    Output* pOutput = pGrid->GetOutput();
    Input* pInput = pGrid->GetInput();

    pGrid->PrintErrorMessage("You have reached a NYT card. Click to continue ...");

    // Highlight all valid knight destinations.
    HighlightRange(pGrid, true);

    // Check whether at least one living player is anywhere in the knight range.
    bool playerExistsInRange = false;
    for (int cellNum = 1; cellNum <= NumVerticalCells * NumHorizontalCells; cellNum++)
    {
        CellPosition testPos(cellNum);
        if (IsInRange(testPos) && pGrid->GetPlayerAtCell(testPos) != NULL)
        {
            playerExistsInRange = true;
            break;
        }
    }

    // The player who stepped on the NYT card chooses two destinations.
    // The same destination may be selected twice.
    for (int selection = 1; selection <= 2; selection++)
        //selection dah counter, kol mara starts w empty pos and no player
    {
        CellPosition selectedPos;
        Player* selectedPlayer = NULL;

        while (true)
        {
            pOutput->PrintMessage("NYT: Click a highlighted cell (selection " +
                to_string(selection) + " of 2).");
            selectedPos = pInput->GetCellClicked();

            if (!IsInRange(selectedPos))
            {
                //if cell chosen isnt highlited
                pOutput->PrintMessage("Invalid cell. Click one of the highlighted knight cells.");
                continue;
            }

            selectedPlayer = pGrid->GetPlayerAtCell(selectedPos);

            // If any player is in the range, only occupied cells may be selected.
            // If nobody is in the range, an empty cell is allowed by the card rules.
            if (playerExistsInRange && selectedPlayer == NULL)
            {
                //If someone is in range but you clicked an empty cell, you must click again.
                pOutput->PrintMessage("Choose a highlighted cell containing a player.");
                continue;
            }

            break;
        }
       
        if (selectedPlayer != NULL)
        {
            // only if there is a player
            int choice = 0;
            while (choice != 1 && choice != 2)
            {
                pOutput->PrintMessage("Choose reward: 1 = +1 life, 2 = +25% current health.");
                choice = pInput->GetInteger(pOutput);
                if (choice != 1 && choice != 2)
                    pOutput->PrintMessage("Invalid choice. Enter 1 for life or 2 for health.");
            }

            if (choice == 1)
            {
                int newLives = selectedPlayer->GetLives() + 1;
                if (newLives > 3)
                    newLives = 3;
                selectedPlayer->SetLives(newLives);
            }
            else
            {
                int currentHealth = selectedPlayer->GetHealth();
                int healthBonus = currentHealth / 4; // 25% of current health
                int newHealth = currentHealth + healthBonus;
                if (newHealth > 100)
                    newHealth = 100;
                selectedPlayer->SetHealth(newHealth);
            }
        }
        // If the range contains no players, the selected empty cell has no target
        // and therefore no reward is applied.
    }

    // Always remove the highlights after the two selections.
    HighlightRange(pGrid, false);
    pOutput->ClearStatusBar();
}
Card* Card_NYT::CloneTo(const CellPosition& newPosition) const
{
    Card_NYT* copy = new Card_NYT(*this);
    copy->position = newPosition;
    return copy;
}