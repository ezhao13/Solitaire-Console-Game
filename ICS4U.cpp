#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>
using namespace std;

class Card {
private:
    int rank;
    char suit;
    bool faceUp;
public:
    Card(): rank(0), suit(' '), faceUp(false) {}
    Card(int rank, char suit): rank(rank), suit(suit), faceUp(false) {}
    Card(int rank, char suit, bool faceUp): rank(rank), suit(suit), faceUp(faceUp) {}
    int getRank() const {
        return rank;
    }
    char getSuit() const {
        return suit;
}   
    bool isFaceUp() const {
        return faceUp;
    }
    void setFace(bool face) {
        faceUp = face;
    }
    char getColour() {
        if (suit == 'D' || suit == 'H') {
            return 'R';
        } else {
            return 'B';
        }
    }
    friend ostream& operator<<(ostream& out, const Card& card) {
        if (!card.isFaceUp()) {
            out << "[ x ]";
            return out;
        }
        string suitSymbol;
        switch (card.getSuit()) {
            case 'D':
                suitSymbol = "\u2666";
                break;
            case 'H':
                suitSymbol = "\u2665";
                break;
            case 'C':
                suitSymbol = "\u2663";
                break;
            case 'S':
                suitSymbol = "\u2660";
                break;
        }

        switch (card.getRank()) {
            case 13:
                out << "[K" << suitSymbol << " ]";
                break;
            case 12:
                out << "[Q" << suitSymbol << " ]";
                break;
            case 11:
                out << "[J" << suitSymbol << " ]";
                break;
            case 10:
                out << "[10" << suitSymbol << "]";
                break;
            case 1:
                out << "[A" << suitSymbol << " ]";
                break;
            default:
                out << "[" << card.getRank() << suitSymbol << " ]";
                break;
        }
        return out;
    }
};

class Deck {
private:
    vector<Card> deck;
public:
    Deck() {
        for (int i = 0; i < 13; i++) {
            deck.push_back(Card(i+1, 'D'));
            deck.push_back(Card(i+1, 'H'));
            deck.push_back(Card(i+1, 'C'));
            deck.push_back(Card(i+1, 'S'));
        }
        srand(time(0));
        random_shuffle(begin(deck), end(deck));
    }

    Deck(int key) {
        for (int i = 1; i <= 6; i++) {
            deck.push_back(Card(i, 'D'));
            deck.push_back(Card(i, 'H'));
            deck.push_back(Card(i, 'C'));
            deck.push_back(Card(i, 'S'));
        }
        deck.push_back(Card(12, 'H'));
        deck.push_back(Card(12, 'C'));
        deck.push_back(Card(12, 'S'));
        deck.push_back(Card(13, 'D'));
        deck.push_back(Card(13, 'H'));
        deck.push_back(Card(13, 'C'));
        deck.push_back(Card(13, 'S'));

        deck.push_back(Card(10, 'S'));
        deck.push_back(Card(11, 'D'));
        deck.push_back(Card(11, 'H'));
        deck.push_back(Card(11, 'C'));
        deck.push_back(Card(11, 'S'));
        deck.push_back(Card(12, 'D'));

        deck.push_back(Card(9, 'C'));
        deck.push_back(Card(9, 'S'));
        deck.push_back(Card(10, 'D'));
        deck.push_back(Card(10, 'H'));
        deck.push_back(Card(10, 'C'));

        deck.push_back(Card(8, 'C'));
        deck.push_back(Card(8, 'S'));
        deck.push_back(Card(9, 'D'));
        deck.push_back(Card(9, 'H'));

        deck.push_back(Card(7, 'S'));
        deck.push_back(Card(8, 'D'));
        deck.push_back(Card(8, 'H'));

        deck.push_back(Card(7, 'H'));
        deck.push_back(Card(7, 'C'));

        deck.push_back(Card(7, 'D'));
    }

    vector<Card> deal() {
        return deck;
    }
    vector<Card> deal(int numCards) {
        vector<Card> removed;
        for (int i = 0; i < numCards; i++) {
            removed.push_back(deck[deck.size()-1]);
            deck.pop_back();
        }
        return removed;
    }
};

class Pile {
protected:
    vector<Card> cards;
public:
    Pile() {}
    Pile(vector<Card> initialCards): cards(initialCards) {}
    vector<Card>& getCards () {
        return cards;
    }
    virtual string getPileType() = 0;
    virtual void display() = 0;
    virtual bool canMove(Pile& destination) = 0;
    virtual void moveCard(Pile& destination) = 0;
    void fileWrite(ofstream& PileFileWrite) {
        for (Card card : cards) {
            PileFileWrite << card.isFaceUp() << card.getSuit() << card.getRank() << " ";
        }
        PileFileWrite << "| ";
    }
    void fileRead(vector<string>& parsedFile) {
        cards.clear();
        while (parsedFile[0] != "|") {
            string card = parsedFile[0];
            int lenCard = card.length();
            bool faceUp;
            if (card[0] == '0') {
                faceUp = false;
            } else {
                faceUp = true;
            }
            char suit = card[1];
            int rank;
            if (lenCard == 3) {
                rank = stoi(card.substr(2, 1));
            } else {
                rank = stoi(card.substr(2, 2));
            }
            cards.push_back(Card(rank, suit, faceUp));
            parsedFile.erase(parsedFile.begin());
        }
        parsedFile.erase(parsedFile.begin());
    }
};

class StockPile : public Pile {
public:
    StockPile() {}
    StockPile(vector<Card> initialCards): Pile(initialCards) {}
    string getPileType() {
        return "StockPile";
    }
    void display() {
        if (cards.empty()) {
            cout << "[empty] ";
        } else {
            cout << cards.back() << " ";
        }
    }
    bool canMove(Pile& destination) {
        if (cards.empty() && destination.getCards().empty()) {
            cout << "The deck you are trying to flip is empty." << endl;
            return false;
        }
        if (destination.getPileType() == "WastePile") {
            return true;
        }
        cout << "The card move you are trying to make is illegal." << endl;
        return false;
    }
    void moveCard(Pile& destination) {

        if (!cards.empty()) {
            cards.back().setFace(true);
            destination.getCards().push_back(cards.back());
            cards.pop_back();
        } else {
            while (!destination.getCards().empty()) {
                destination.getCards().back().setFace(false);
                cards.push_back(destination.getCards().back());
                destination.getCards().pop_back();
            }
        }
    }
};

class WastePile : public Pile {
public:
    WastePile() {}
    string getPileType() {
        return "WastePile";
    }
    void display() {
        if (cards.empty()) {
            cout << "[empty]" << endl;
        } else {
            cout << cards.back() << endl;
        }
    }
    bool canMove(Pile& destination) {
        if (cards.empty()) {
            cout << "The pile card you are trying to move is empty." << endl;
            return false;
        }
        
        if (destination.getPileType() == "FoundationPile") {
            if (destination.getCards().empty()) {
                if (cards.back().getRank() == 1) {
                    return true;
                }
            } else {
                if (cards.back().getRank() == destination.getCards().back().getRank() + 1) {
                    return true;
                }
            }

        } else if (destination.getPileType() == "TableauPile") {
            if (destination.getCards().empty()) {
                if (cards.back().getRank() == 13) {
                    return true;
                }

            } else {
                if (cards.back().getColour() != destination.getCards().back().getColour() && cards.back().getRank() == destination.getCards().back().getRank() - 1 && destination.getCards().back().isFaceUp()) {
                    return true;
                }
            }
        }
        cout << "The card move you are trying to make is illegal." << endl;
        return false;
    }
    void moveCard(Pile& destination) {
        destination.getCards().push_back(cards.back());
        cards.pop_back();
    }
};

class TableauPile : public Pile {
public:
    TableauPile() {}
    TableauPile(vector<Card> initialCards): Pile(initialCards) {}
    void revealCard() {
        cards.back().setFace(true);
    }
    string getPileType() {
        return "TableauPile";
    }
    void display() {
        cout << "Default tableau pile";
    }
    void display(TableauPile tableau[]) {
        int maxCards = 0;
        for (int i = 0; i < 7; i++) {
            if (maxCards < tableau[i].cards.size()) {
                maxCards = tableau[i].cards.size();
            }
        }

        for (int row = 0; row < maxCards; row++) {
            for (int column = 0; column < 7; column++) {
                if (row == 0 && tableau[column].cards.size() == 0) {
                    cout << "empty ";
                    continue;
                }
                if (tableau[column].cards.size() > row) {
                    cout << tableau[column].cards[row] << " ";
                } else {
                    cout << "      ";
                }
            }
            cout << endl;
        }
    }  
    int linearSearch(vector<Card> cards, int rank, int current = 0) {
        if (current >= cards.size()) {
            return -1;
        }
        if (cards[current].getRank() == rank && cards[current].isFaceUp()) {
            return current;
        }
        return linearSearch(cards, rank, current + 1);
    }
    bool canMove(Pile& destination) {
        if (cards.empty()) {
            cout << "The pile card you are trying to move is empty." << endl;
            return false;
        }
        
        if (destination.getPileType() == "FoundationPile") {
            if (destination.getCards().empty()) {
                if (cards.back().getRank() == 1) {
                    return true;
                }
            } else {
                if (cards.back().getRank() == destination.getCards().back().getRank() + 1) {
                    return true;
                }
            }

        }
        cout << "The card move you are trying to make is illegal." << endl;
        return false;
    }
    bool canMove(Pile& destination, int rank) {
        if (cards.empty()) {
            cout << "The pile card you are trying to move is empty." << endl;
            return false;
        }

        int index = linearSearch(cards, rank);

        if (index == -1) {
            cout << "The rank you are trying to move does not exist in the pile." << endl;
            return false;
        }

        if (destination.getPileType() == "TableauPile") {
            if (destination.getCards().empty()) {
                if (rank == 13) {
                    return true;
                }

            } else {
                if (cards[index].getColour() != destination.getCards().back().getColour() && rank == destination.getCards().back().getRank() - 1 && destination.getCards().back().isFaceUp()) {
                    return true;
                }
            }
        }
        cout << "The card move you are trying to make is illegal." << endl;
        return false;
    }
    void moveCard(Pile& destination) {
        if (cards.back().getRank() >= 1 && cards.back().getRank() <= 13) {
            destination.getCards().push_back(cards.back());
        }
        cards.pop_back();
    }
    void moveCard(Pile& destination, int rank) {

        vector<Card> move;
        while (cards.back().getRank() <= rank && cards.back().isFaceUp()) {
            
            if (cards.back().getRank() >= 1 && cards.back().getRank() <= 13) {
                move.push_back(cards.back());
            }
            cards.pop_back();
        }

        while (!move.empty()) {
            destination.getCards().push_back(move.back());
            move.pop_back();
        }
    }
};

class FoundationPile : public Pile {
protected:
    char suit;
public:
    FoundationPile() {}
    FoundationPile(char suit): suit(suit) {}
    string getPileType() {
        return "FoundationPile";
    }
    void display() {
        string suitSymbol;
        switch (suit) {
            case 'D':
                suitSymbol = "\u2666";
                break;
            case 'H':
                suitSymbol = "\u2665";
                break;
            case 'C':
                suitSymbol = "\u2663";
                break;
            case 'S':
                suitSymbol = "\u2660";
                break;
            default:
                suitSymbol = "null";
        }
        if (cards.empty()) {
            cout << "[empty" << suitSymbol << "] ";
        } else {
            cout << cards.back() << " ";
        }
    }  
    bool canMove(Pile& destination) {
        if (cards.empty()) {
            cout << "The pile card you are trying to move is empty." << endl;
            return false;
        }
        
        if (destination.getPileType() == "TableauPile") {
            if (destination.getCards().empty()) {
                if (cards.back().getRank() == 13) {
                    return true;
                }

            } else {
                if (cards.back().getColour() != destination.getCards().back().getColour() && cards.back().getRank() == destination.getCards().back().getRank() - 1 && destination.getCards().back().isFaceUp()) {
                    return true;
                }
            }
        }
        cout << "The card move you are trying to make is illegal." << endl;
        return false;
    }
    void moveCard(Pile& destination) {
        destination.getCards().push_back(cards.back());
        cards.pop_back();
    }
};

bool isNum(string input) {
    for (char character : input) {
        if (!isdigit(character)) {
            return false;
        }
    }
    return true;
}

bool isSuit(string input) {
    if (input[0] != 'd' && input[0] != 'h' && input[0] != 'c' && input[0] != 's') {
        return false;
    }
    return true;
}

void fileWriteGame(ofstream& PileFileWrite, StockPile& stockpile, WastePile& wastepile, FoundationPile& diamondFoundation, FoundationPile& heartFoundation, FoundationPile& clubFoundation, FoundationPile& spadeFoundation, TableauPile tableau[]) {
    stockpile.fileWrite(PileFileWrite);
    wastepile.fileWrite(PileFileWrite);
    diamondFoundation.fileWrite(PileFileWrite);
    heartFoundation.fileWrite(PileFileWrite);
    clubFoundation.fileWrite(PileFileWrite);
    spadeFoundation.fileWrite(PileFileWrite);
    for (int i = 0; i < 7; i++) {
        tableau[i].fileWrite(PileFileWrite);
    }
    PileFileWrite << endl;
}

void undo(StockPile& stockpile, WastePile& wastepile, FoundationPile& diamondFoundation, FoundationPile& heartFoundation, FoundationPile& clubFoundation, FoundationPile& spadeFoundation, TableauPile tableau[]) {
    ifstream PileFileRead("history.txt");
    string line;
    vector<string> lines;
    while (getline(PileFileRead, line)) {
        if (!line.empty()) {
            lines.push_back(line);
        }
    }
    lines.pop_back();

    PileFileRead.close();

    if (lines.empty()) {
        cout << "There are no moves to undo." << endl;
        return;
    }

    ofstream PileFileUndo("history.txt");
    for (string i : lines) {
        PileFileUndo << i << endl;
    }
    PileFileUndo.close();

    vector<string> words;
    stringstream ss(lines.back());
    string word;
    while (ss >> word) {
        words.push_back(word);
    }

    stockpile.fileRead(words);
    wastepile.fileRead(words);
    diamondFoundation.fileRead(words);
    heartFoundation.fileRead(words);
    clubFoundation.fileRead(words);
    spadeFoundation.fileRead(words);
    for (int i = 0; i < 7; i++) {
        tableau[i].fileRead(words);
    }
}

void help() {
    cout << "\nFlip - Flips the top card from the stockpile to the waste pile." << endl;
    cout << "Move location to location - Moves a card from one location to another." << endl;
    cout << "   Locations:" << endl;
    cout << "    - Deck (cards flipped from the deck)" << endl;
    cout << "    - Tableau # (must include a number between 1-7)" << endl;
    cout << "    - Foundation" << endl;
    cout << "    Note: when moving cards from foundation to tableau, the suit must be specified. E.g. \"Move foundation diamond to tableau 1\"" << endl;
    cout << "Undo - Undoes the last move." << endl;
    cout << "Quit - Quits the game.\n" << endl;

    cout << "Press enter to continue: ";
    cin.ignore();
}

int main()
{
    Deck deck(1); // Fastest possible game: flip through entire deck, move deck to foundation x24, move tableau # to foundation x28

    //Deck deck;  // Regular game
    TableauPile tableau[7];
    for (int i = 0; i < 7; i++) {
        tableau[i] = TableauPile(deck.deal(i+1));
        tableau[i].revealCard();
    }
    StockPile stockpile(deck.deal());
    WastePile wastepile;
    FoundationPile diamondFoundation('D'), heartFoundation('H'), clubFoundation('C'), spadeFoundation('S');

    ofstream PileFileWrite("history.txt");
    fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);

    cout << "Welcome to Terminal Solitaire!" << endl;

    while (true) {
        cout << "\nDeck" << endl;
        stockpile.display();
        wastepile.display();
        cout << "\nFoundation Piles" << endl;
        diamondFoundation.display();
        heartFoundation.display();
        clubFoundation.display();
        spadeFoundation.display();
        cout << "\n\nTableau" << endl;
        tableau[0].display(tableau);

        if (diamondFoundation.getCards().size() == 13 && heartFoundation.getCards().size() == 13 && clubFoundation.getCards().size() == 13 && spadeFoundation.getCards().size() == 13) {
            cout << "\nCongratulations! You have won the game!" << endl;
            break;
        }

        string user;
        cout << "\nYour move: ";
        getline(cin, user);

        for (int i = 0; i < user.length(); i++) {
            user[i] = tolower(user[i]);
        }
        vector<string> input; 
        stringstream ss(user);
        string word;
        while (ss >> word) {
            input.push_back(word);
        }
      
        if (input.size() == 1) {
            if (input[0] == "flip") {
                if (stockpile.canMove(wastepile)) {
                    stockpile.moveCard(wastepile);
                    fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                }

            } else if (input[0] == "undo") {
                PileFileWrite.close();
                undo(stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                PileFileWrite.open("history.txt", ios::app);
            } else if (input[0] == "quit") {
                break;

            } else if (input[0] == "help") {
                help();

            } else {
                cout << "Invalid command. For more information, type \"help\" to see the list of commands." << endl;
            }
        } else if (input.size() == 4) {
            if (input[0] == "move" && input[1] == "deck" && input[2] == "to" && input[3] == "foundation") {
            
                if (!wastepile.getCards().empty()) {
                    switch (wastepile.getCards().back().getSuit()) {
                        case 'D':
                            if (wastepile.canMove(diamondFoundation)) {
                                wastepile.moveCard(diamondFoundation);
                                fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                            }
                            break;
                        case 'H':
                            if (wastepile.canMove(heartFoundation)) {
                                wastepile.moveCard(heartFoundation);
                                fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                            }
                            break;
                        case 'C':
                            if (wastepile.canMove(clubFoundation)) {
                                wastepile.moveCard(clubFoundation);
                                fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                            }
                            break;
                        case 'S':
                            if (wastepile.canMove(spadeFoundation)) {
                                wastepile.moveCard(spadeFoundation);
                                fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                            }
                            break;
                    }
                } else {
                    cout << "The pile card you are trying to move is empty." << endl;
                }

            } else {
                cout << "Invalid command. For more information, type \"help\" to see the list of commands." << endl;
            }
        } else if (input.size() == 5) {
            if (input[0] == "move" && input[1] == "deck" && input[2] == "to" && input[3] == "tableau" && isNum(input[4])) {
                
                int tableauIndex = stoi(input[4]) - 1;
                if (tableauIndex <= 6 && tableauIndex >= 0) {
                    if (wastepile.canMove(tableau[tableauIndex])) {
                        wastepile.moveCard(tableau[tableauIndex]);
                        fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                    }
                } else {
                    cout << "Invalid tableau number, please enter a tableau number between (1-7). For more information, type \"help\" to see the list of commands." << endl;
                }

            } else if (input[0] == "move" && input[1] == "tableau" && isNum(input[2]) && input[3] == "to" && input[4] == "foundation") {
                
                int tableauIndex = stoi(input[2]) - 1;
                if (tableauIndex <= 6 && tableauIndex >= 0) {
                    
                    if (!tableau[tableauIndex].getCards().empty()) {
                        switch (tableau[tableauIndex].getCards().back().getSuit()) {
                            case 'D':
                                if (tableau[tableauIndex].canMove(diamondFoundation)) {
                                    tableau[tableauIndex].moveCard(diamondFoundation);
                                    tableau[tableauIndex].revealCard();
                                    fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                                }
                                break;
                            case 'H':
                                if (tableau[tableauIndex].canMove(heartFoundation)) {
                                    tableau[tableauIndex].moveCard(heartFoundation);
                                    tableau[tableauIndex].revealCard();
                                    fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                                }
                                break;
                            case 'C':
                                if (tableau[tableauIndex].canMove(clubFoundation)) {
                                    tableau[tableauIndex].moveCard(clubFoundation);
                                    tableau[tableauIndex].revealCard();
                                    fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                                }
                                break;
                            case 'S':
                                if (tableau[tableauIndex].canMove(spadeFoundation)) {
                                    tableau[tableauIndex].moveCard(spadeFoundation);
                                    tableau[tableauIndex].revealCard();
                                    fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                                }
                                break;
                        }
                    } else {
                        cout << "The pile card you are trying to move is empty." << endl;
                    }

                } else {
                    cout << "Invalid tableau number, please enter a tableau number between (1-7). For more information, type \"help\" to see the list of commands." << endl;
                }

            } else {
                cout << "Invalid command. For more information, type \"help\" to see the list of commands." << endl;
            }
        } else if (input.size() == 6) {
            if (input[0] == "move" && input[1] == "tableau" && isNum(input[2]) && input[3] == "to" && input[4] == "tableau" && isNum(input[5])) {
            
                int tableauIndex1 = stoi(input[2]) - 1;
                if (tableauIndex1 <= 6 && tableauIndex1 >= 0) {
                    
                    int tableauIndex2 = stoi(input[5]) - 1;
                    if (tableauIndex2 <= 6 && tableauIndex2 >= 0) {

                        string card;
                        cout << "Which card would you like to move: ";
                        cin >> card;
                        int rank = -1;
                        if (toupper(card[0]) == 'K') {
                            rank = 13;
                        } else if (toupper(card[0]) == 'Q') {
                            rank = 12;
                        } else if (toupper(card[0]) == 'J') {
                            rank = 11;
                        } else if (toupper(card[0]) == 'A') {
                            rank = 1;
                        } else if (isNum(card)) {
                            rank = stoi(card);
                        }    
                        if (rank <= 13 && rank >= 1) {
                            if (tableau[tableauIndex1].canMove(tableau[tableauIndex2], rank)) {
                                tableau[tableauIndex1].moveCard(tableau[tableauIndex2], rank);
                                tableau[tableauIndex1].revealCard();
                                fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                            }
                            cin.ignore();
                        } else {
                            cout << "Please input a valid card number." << endl;
                        }
                    
                    } else {
                        cout << "Invalid tableau number to move to, please enter a tableau number between (1-7). For more information, type \"help\" to see the list of commands." << endl;
                    }

                } else {
                    cout << "Invalid tableau number to move from, please enter a tableau number between (1-7). For more information, type \"help\" to see the list of commands." << endl;
                }

            } else if (input[0] == "move" && input[1] == "foundation" && isSuit(input[2]) && input[3] == "to" && input[4] == "tableau" && isNum(input[5])) {
                
                int tableauIndex = stoi(input[5]) - 1;
                if (tableauIndex <= 6 && tableauIndex >= 0) {
                        
                    switch(input[2][0]) {
                        case 'd':
                            if (diamondFoundation.canMove(tableau[tableauIndex])) {
                                diamondFoundation.moveCard(tableau[tableauIndex]);
                                fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                            }
                            break;
                        case 'h':
                            if (heartFoundation.canMove(tableau[tableauIndex])) {
                                heartFoundation.moveCard(tableau[tableauIndex]);
                                fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                            }
                            break;
                        case 'c':
                            if (clubFoundation.canMove(tableau[tableauIndex])) {
                                clubFoundation.moveCard(tableau[tableauIndex]);
                                fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                            }
                            break;
                        case 's':
                            if (spadeFoundation.canMove(tableau[tableauIndex])) {
                                spadeFoundation.moveCard(tableau[tableauIndex]);
                                fileWriteGame(PileFileWrite, stockpile, wastepile, diamondFoundation, heartFoundation, clubFoundation, spadeFoundation, tableau);
                            }
                            break;
                    }

                } else {
                    cout << "Invalid tableau number, please enter a tableau number between (1-7). For more information, type \"help\" to see the list of commands." << endl;
                }

            } else {
                cout << "Invalid command. For more information, type \"help\" to see the list of commands." << endl;
            }
        } else {
            cout << "Invalid command. For more information, type \"help\" to see the list of commands." << endl;
        }
         
    }

    cout << "\nThank you for playing Terminal Solitaire!" << endl;

    PileFileWrite.close();

    ofstream deleteContents("history.txt", ios::trunc);
    deleteContents.close();

    return 0;
}
