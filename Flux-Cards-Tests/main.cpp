
#include <cassert>
#include <iostream>

#include "Deck.h"
#include "Card.h"

using namespace std;

int main()
{
    // Create a deck for testing.
    Deck deck;

    // Create a card with known properties.
    Card testCard('C', "Mars", true);

    // Verify that the card getters return the expected values.
    assert(testCard.getValue() == 'C');
    assert(testCard.getSuit() == "Mars");
    assert(testCard.getCharge() == true);

    cout << "Card properties test passed!" << endl;

    // Create a card with a negative charge.
    Card negativeCard('E', "Saturn", false);

    // Verify the card properties.
    assert(negativeCard.getValue() == 'E');
    assert(negativeCard.getSuit() == "Saturn");
    assert(negativeCard.getCharge() == false);

    cout << "Negative charge card test passed!" << endl;

    // Verify that the deck contains exactly 50 cards.
    assert(deck.getCardCount() == 50);

    cout << "Deck size test passed!" << endl;

    // Verify that the first and last cards can be retrieved.
    assert(deck.getCard(0) != nullptr);
    assert(deck.getCard(49) != nullptr);

    cout << "Valid card index tests passed!" << endl;

    // Verify that invalid card indices return nullptr.
    assert(deck.getCard(50) == nullptr);
    assert(deck.getCard(100) == nullptr);

    cout << "Invalid card index tests passed!" << endl;

    // Check that no two cards have identical properties.
    bool hasDuplicates = false;

    for (size_t i = 0; i < deck.getCardCount(); i++)
    {
        const Card* firstCard = deck.getCard(i);

        for (size_t j = i + 1; j < deck.getCardCount(); j++)
        {
            const Card* secondCard = deck.getCard(j);

            if (firstCard->getValue() == secondCard->getValue() &&
                firstCard->getSuit() == secondCard->getSuit() &&
                firstCard->getCharge() == secondCard->getCharge())
            {
                hasDuplicates = true;
            }
        }
    }

    assert(!hasDuplicates);

    cout << "Unique cards test passed!" << endl;

    // Store the original card positions.
    const Card* originalCards[50];

    for (size_t i = 0; i < deck.getCardCount(); i++)
    {
        originalCards[i] = deck.getCard(i);
    }

    // Shuffle the deck.
    deck.shuffle();

    // Check whether at least one card has changed position.
    bool orderChanged = false;

    for (size_t i = 0; i < deck.getCardCount(); i++)
    {
        if (originalCards[i] != deck.getCard(i))
        {
            orderChanged = true;
            break;
        }
    }

    assert(orderChanged);

    cout << "Deck shuffle test passed!" << endl;

    // Verify that every original card remains in the deck.
    for (size_t i = 0; i < deck.getCardCount(); i++)
    {
        bool cardFound = false;

        for (size_t j = 0; j < deck.getCardCount(); j++)
        {
            if (originalCards[i] == deck.getCard(j))
            {
                cardFound = true;
                break;
            }
        }

        assert(cardFound);
    }

    cout << "Shuffle card preservation test passed!" << endl;

    return 0;
}
