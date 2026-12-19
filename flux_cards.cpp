// flux_cards_start.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include "Card.h"
#include "Deck.h"
#include "FluxGame.h"

#include <cstddef>
#include <iostream>

using namespace std;

/**
 * @brief Displays all cards in the deck.
 *
 * @param deck The deck to display.
 */
void displayDeck(const Deck& deck);

int main()
{
	Deck myDeck;
	cout << "Total cards: " << myDeck.getCardCount() << endl;
	cout << "Before Shuffle:" << endl;
	displayDeck(myDeck);

	// Shuffle the deck.
	myDeck.shuffle();

	cout << "After Shuffle:" << endl;
	displayDeck(myDeck);

	// Check the deck for duplicate cards.
	bool hasDuplicates = false;

	for (size_t i = 0; i < myDeck.getCardCount(); i++)
	{
		const Card* card1 = myDeck.getCard(i);

		for (size_t j = i + 1; j < myDeck.getCardCount(); j++)
		{
			const Card* card2 = myDeck.getCard(j);

			if (card1->getValue() == card2->getValue() &&
				card1->getSuit() == card2->getSuit() &&
				card1->getCharge() == card2->getCharge())
			{
				hasDuplicates = true;
			}
		}
	}

	if (hasDuplicates)
	{
		cout << "Duplicate cards found!" << endl;
	}
	else
	{
		cout << "All cards are unique!" << endl;
	}

	// Create and start a new Flux Deck game.
	FluxGame game;
	game.play();
}

void displayDeck(const Deck& deck)
{
	for (size_t i = 0; i < deck.getCardCount(); i++)
	{
		const Card* currentCard = deck.getCard(i);

		if (currentCard != nullptr)
		{
			cout << currentCard->getValue()
				<< " of " << currentCard->getSuit()
				<< " with a "
				<< (currentCard->getCharge() ? "Positive" : "Negative")
				<< " charge" << endl;
		}
	}
}
