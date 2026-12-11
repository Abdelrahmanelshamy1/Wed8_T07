#include "Card_NYT.h"
#include <fstream>

Card_NYT::Card_NYT(const CellPosition& pos)
	: ChessCard(pos)
{
	cardCode = "NYT";
}

Card* Card_NYT::CloneTo(const CellPosition& newPosition) const
{
	Card_NYT* copy = new Card_NYT(*this);
	copy->position = newPosition;
	return copy;
}

Card_NYT::~Card_NYT(void)
{
}

void Card_NYT::ReadCardInputs(Grid* pGrid)
{
	// No inputs
}

bool Card_NYT::IsInRange(const CellPosition& pos) const
{
	int dr = abs(pos.VCell() - position.VCell());
	int dc = abs(pos.HCell() - position.HCell());

	return (dr == 2 && dc == 1) ||
		(dr == 1 && dc == 2);
}

void Card_NYT::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ">. Click to continue ...");

	HighlightRange(pGrid, true);

	for (int i = 0; i < 2; i++)
	{
		CellPosition pos = WaitForClickInRange(pGrid);

		Player* target =
			pGrid->GetOtherPlayerAtCell(pos, pPlayer);

		if (target != NULL)
		{
			Input* pInput = pGrid->GetInput();
			Output* pOutput = pGrid->GetOutput();

			pOutput->PrintMessage("Enter bonus type (life/health)");

			string choice =
				pInput->GetString(pOutput);

			if (choice == "life")
			{
				target->SetLives(
					target->GetLives() + 1);
			}
			else
			{
				int bonus =
					target->GetHealth() / 4;

				target->SetHealth(
					target->GetHealth() + bonus);
			}
		}
	}

	HighlightRange(pGrid, false);
}

void Card_NYT::SaveExtras(ofstream& OutFile)
{
}

void Card_NYT::Load(ifstream& Infile)
{
	Card::Load(Infile);
}