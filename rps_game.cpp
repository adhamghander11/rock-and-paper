#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

// ==================== CLASS: Choice ====================
class Choice {
public:
    enum Type { ROCK = 1, PAPER = 2, SCISSORS = 3 };

private:
    Type type;

public:
    Choice(Type t) : type(t) {}
    Choice(int n) : type(static_cast<Type>(n)) {}

    Type getType() const { return type; }

    string getName() const {
        switch (type) {
            case ROCK:     return "Rock";
            case PAPER:    return "Paper";
            case SCISSORS: return "Scissors";
        }
        return "";
    }

    string getEmoji() const {
        switch (type) {
            case ROCK:     return "🪨";
            case PAPER:    return "📄";
            case SCISSORS: return "✂️ ";
        }
        return "";
    }

    // Returns 1 if this beats other, -1 if loses, 0 if draw
    int versus(const Choice& other) const {
        if (type == other.type) return 0;
        if ((type == ROCK     && other.type == SCISSORS) ||
            (type == SCISSORS && other.type == PAPER)    ||
            (type == PAPER    && other.type == ROCK))
            return 1;
        return -1;
    }
};

// ==================== CLASS: Player (Abstract) ====================
class Player {
protected:
    string name;
    char   symbol;
    int    wins;
    int    losses;
    int    draws;

public:
    Player(const string& n, char s)
        : name(n), symbol(s), wins(0), losses(0), draws(0) {}
    virtual ~Player() {}

    string getName()   const { return name; }
    char   getSymbol() const { return symbol; }
    int    getWins()   const { return wins; }
    int    getLosses() const { return losses; }
    int    getDraws()  const { return draws; }

    void addWin()   { wins++; }
    void addLoss()  { losses++; }
    void addDraw()  { draws++; }

    virtual Choice getChoice() = 0;

    void displayInfo() const {
        cout << "  " << name << " [" << symbol << "]"
             << "  W:" << wins << "  L:" << losses << "  D:" << draws << "\n";
    }
};

// ==================== CLASS: HumanPlayer ====================
class HumanPlayer : public Player {
public:
    HumanPlayer(const string& n, char s) : Player(n, s) {}

    Choice getChoice() override {
        cout << "\n  " << name << "'s turn [" << symbol << "]\n";
        cout << "  1. Rock  🪨\n";
        cout << "  2. Paper  📄\n";
        cout << "  3. Scissors  ✂️\n";
        cout << "  Choice: ";

        int pick;
        while (true) {
            if (cin >> pick && pick >= 1 && pick <= 3)
                return Choice(pick);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  \033[33mInvalid! Enter 1, 2, or 3: \033[0m";
        }
    }
};

// ==================== CLASS: AIPlayer ====================
class AIPlayer : public Player {
public:
    AIPlayer(const string& n, char s) : Player(n, s) {}

    Choice getChoice() override {
        int pick = (rand() % 3) + 1;
        Choice c(pick);
        cout << "\n  \033[36mAI chose: " << c.getEmoji() << " " << c.getName() << "\033[0m\n";
        return c;
    }
};

// ==================== CLASS: Round ====================
class Round {
private:
    int    roundNumber;
    Choice p1Choice;
    Choice p2Choice;
    int    result; // 1 = p1 wins, -1 = p2 wins, 0 = draw

public:
    Round(int num, Choice c1, Choice c2)
        : roundNumber(num), p1Choice(c1), p2Choice(c2), result(c1.versus(c2)) {}

    int getResult()   const { return result; }

    void display(const string& p1name, const string& p2name) const {
        cout << "\n  ┌─────────────────────────────┐\n";
        cout << "  │        Round " << roundNumber << " Result        │\n";
        cout << "  ├─────────────────────────────┤\n";
        cout << "  │  " << p1name << ":  "
             << p1Choice.getEmoji() << " " << p1Choice.getName() << "\n";
        cout << "  │  " << p2name << ":  "
             << p2Choice.getEmoji() << " " << p2Choice.getName() << "\n";
        cout << "  ├─────────────────────────────┤\n";
        if (result == 0)
            cout << "  │  \033[33m🤝 Draw!\033[0m\n";
        else if (result == 1)
            cout << "  │  \033[32m🏆 " << p1name << " wins!\033[0m\n";
        else
            cout << "  │  \033[32m🏆 " << p2name << " wins!\033[0m\n";
        cout << "  └─────────────────────────────┘\n";
    }
};

// ==================== CLASS: Game ====================
class Game {
private:
    vector<Player*> players;
    vector<Round>   history;
    int             roundsPlayed;

    void displayScores() const {
        cout << "\n  ── Scores ──\n";
        for (auto p : players) p->displayInfo();
        cout << "\n";
    }

    void playRound() {
        roundsPlayed++;
        cout << "\n\033[1m  ══ Round " << roundsPlayed << " ══\033[0m";

        Choice c1 = players[0]->getChoice();
        Choice c2 = players[1]->getChoice();

        Round r(roundsPlayed, c1, c2);
        r.display(players[0]->getName(), players[1]->getName());
        history.push_back(r);

        int res = r.getResult();
        if (res == 1) {
            players[0]->addWin();
            players[1]->addLoss();
        } else if (res == -1) {
            players[1]->addWin();
            players[0]->addLoss();
        } else {
            players[0]->addDraw();
            players[1]->addDraw();
        }

        displayScores();
    }

public:
    Game() : roundsPlayed(0) {
        srand(static_cast<unsigned>(time(nullptr)));
    }

    ~Game() {
        for (auto p : players) delete p;
    }

    void run() {
        cout << "\n\033[1m╔═══════════════════════════════════╗\033[0m\n";
        cout << "\033[1m║  ROCK PAPER SCISSORS  (C++ / OOP) ║\033[0m\n";
        cout << "\033[1m╚═══════════════════════════════════╝\033[0m\n\n";
        cout << "  Choose mode:\n";
        cout << "  1. Player vs Player\n";
        cout << "  2. Player vs AI\n";
        cout << "  Choice: ";

        int choice;
        while (!(cin >> choice) || (choice != 1 && choice != 2)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Enter 1 or 2: ";
        }

        string p1;
        cout << "\n  Player 1 name: ";
        cin >> p1;
        players.push_back(new HumanPlayer(p1, '1'));

        if (choice == 1) {
            string p2;
            cout << "  Player 2 name: ";
            cin >> p2;
            players.push_back(new HumanPlayer(p2, '2'));
        } else {
            players.push_back(new AIPlayer("AI", 'A'));
        }

        cout << "\n  \033[32mGame on! Good luck!\033[0m\n";

        while (true) {
            playRound();
            cout << "  Play again? (y/n): ";
            char again;
            cin >> again;
            if (again != 'y' && again != 'Y') break;
        }

        // Final results
        cout << "\n\033[1m  ══════════════════════════\033[0m\n";
        cout << "\033[1m         FINAL RESULTS      \033[0m\n";
        cout << "\033[1m  ══════════════════════════\033[0m\n";
        displayScores();

        int w0 = players[0]->getWins();
        int w1 = players[1]->getWins();
        if      (w0 > w1)
            cout << "  \033[32m🏆 Overall Winner: " << players[0]->getName() << "!\033[0m\n\n";
        else if (w1 > w0)
            cout << "  \033[32m🏆 Overall Winner: " << players[1]->getName() << "!\033[0m\n\n";
        else
            cout << "  \033[33m🤝 Overall Draw!\033[0m\n\n";
    }
};

// ==================== MAIN ====================
int main() {
    Game game;
    game.run();
    return 0;
}
