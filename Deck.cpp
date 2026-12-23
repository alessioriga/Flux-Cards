#include "Deck.h"

#include <algorithm>
#include <random>

using namespace std;

Deck::Deck()
{
	// Reserve enough space for all 50 cards.
	this->cards.reserve(50);

	string suits[5] = {
		"Mercury", "Venus", "Mars", "Jupiter", "Saturn"
	};

	char values[5] = { 'A', 'B', 'C', 'D', 'E' };

	bool charges[2] = { true, false };

	string currentSuit;
	char currentValue;
	bool currentCharge;

	// Iterate through each planetary suit.
	for (int suitCounter = 0; suitCounter < 5; suitCounter++)
	{
		currentSuit = suits[suitCounter];

		// Iterate through each card value.
		for (int valueCounter = 0; valueCounter < 5; valueCounter++)
		{
			currentValue = values[valueCounter];

			// Iterate through both possible charges.
			for (int chargeCounter = 0; chargeCounter < 2; chargeCounter++)
			{
				currentCharge = charges[chargeCounter];

				// Dynamically allocate a new card.
				Card* newCard = new Card(currentValue, currentSuit, currentCharge);
				// Add the card pointer to the deck.
				cards.push_back(newCard);

			}

		}
	}

}

Deck::~Deck()
{
	// Release the memory allocated for each card.
	for (Card* card : cards)
	{
		delete card;
	}
}

size_t Deck::getCardCount() const
{
	return this->cards.size();
}

const Card* Deck::getCard(std::size_t index) const
{
	if (index < cards.size())
	{
		return cards[index];
	}
	else
	{
		return nullptr;
	}
}

void Deck::shuffle()
{
	random_device rd;
	mt19937 generator(rd());

	std::shuffle(this->cards.begin(), this->cards.end(), generator);
}