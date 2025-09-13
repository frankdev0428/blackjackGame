
#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <random>
using namespace std;
// to EXECUTE THE PROGRAM MANUAL THRU TERMINAL g++ -std=c++11 duplicated.cpp -o duplicated
// ./duplicated in text file
// Implementation of the ADT Card to include suit and rank.
struct Card {
    string suit;
    string rank;
    int value;
};

void display(const Card& c) {
    cout << c.rank << " of " << c.suit;
}

// Implementation of the ADT Deck, representing a standard deck of 52 cards.
struct Deck {
    vector<Card> cards;
};

void initialize(Deck& d) {
    string suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    string ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    int values[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};

    d.cards.clear();
    for (const string& suit : suits) {
        for (int i = 0; i < 13; i++) {
            d.cards.push_back({suit, ranks[i], values[i]});
        }
    }
}

void shuffle(Deck& d) {
    srand(time(0));
    random_device rd;
    mt19937 g(rd());
    shuffle(d.cards.begin(), d.cards.end(), g);
}

Card deal(Deck& d) {
    Card c = d.cards.back();
    d.cards.pop_back();
    return c;
}

void display(const Deck& d) {
    for (const Card& c : d.cards) {
        display(c);
        cout << endl;
    }
}

// Implementation of the ADT Hand
struct Hand {
    vector<Card> cards;
};

void addCard(Hand& h, const Card& c) {
    h.cards.push_back(c);
}

int handValue(const Hand& h) {
    int value = 0;
    int aceCount = 0;
    for (const Card& c : h.cards) {
        value += c.value;
        if (c.rank == "A") aceCount++;
    }
    while (value > 21 && aceCount > 0) {
        value -= 10;
        aceCount--;
    }
    return value;
}

void displayHands(bool showhole, const Hand& dealer, const Hand& player) {
    cout << "Dealer's hand: ";
    if (showhole) {
        for (const Card& c : dealer.cards) {
            display(c);
            cout << " ";
        }
    } else {
        display(dealer.cards[0]);
        cout << " [Hidden]";
    }
    cout << endl;

    cout << "Player's hand: ";
    for (const Card& c : player.cards) {
        display(c);
        cout << " ";
    }
    cout << endl;
}

void playerTurn(Hand& h, Deck& d) {
    while (true) {
        cout << "Your hand value: " << handValue(h) << endl;
        if (handValue(h) > 21) {
            cout << "You busted!" << endl;
            return;
        }
        cout << "Do you want to hit or stand? (h/s): ";
        char choice;
        cin >> choice;
        if (choice == 'h') {
            addCard(h, deal(d));
        } else {
            break;
        }
    }
}

void dealerTurn(Hand& h, Deck& d) {
    while (handValue(h) < 17) {
        addCard(h, deal(d));
    }
    cout << "Dealer's hand value: " << handValue(h) << endl;
    if (handValue(h) > 21) {
        cout << "Dealer busted!" << endl;
    }
}

void decideWinner(const Hand& dealer, const Hand& player) {
    int dealerValue = handValue(dealer);
    int playerValue = handValue(player);

    if (playerValue > 21) {
        cout << "Dealer wins!" << endl;
    } else if (dealerValue > 21 || playerValue > dealerValue) {
        cout << "Player wins!" << endl;
    } else if (dealerValue > playerValue) {
        cout << "Dealer wins!" << endl;
    } else {
        cout << "It's a push!" << endl;
    }
}

int main() {
    while (true) {
        Hand player, dealer;
        Deck playdeck;

        initialize(playdeck);
        shuffle(playdeck);

        // Deal two cards to everyone to start the round.
        for (int k = 1; k <= 2; k++) {
            addCard(player, deal(playdeck));
            addCard(dealer, deal(playdeck));
        }

        displayHands(false, dealer, player);
        playerTurn(player, playdeck);
        if (handValue(player) <= 21) {
            dealerTurn(dealer, playdeck);
        }
        displayHands(true, dealer, player);
        decideWinner(dealer, player);

        if (playdeck.cards.size() <= 14) {
            cout << "Reshuffling the deck..." << endl;
            initialize(playdeck);
            shuffle(playdeck);
        }

        cout << "Do you want to play another round? (y/n): ";
        char playAgain;
        cin >> playAgain;
        cout << endl;
        cout << "----------------------------------------------" << endl;
        cout << endl;
        if (playAgain != 'y') {
            break;
        }

    }

    return 0;
}

