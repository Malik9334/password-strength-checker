#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// ================= PLAYER =================
class Player {
private:
    string name;
    int score;

public:
    Player(string n) : name(n), score(0) {}

    void addScore(int s) { score += s; }
    int getScore() { return score; }
    string getName() { return name; }
};

// ================= DIFFICULTY (POLYMORPHISM) =================
class Difficulty {
public:
    virtual int getMaxAttempts() = 0;
    virtual int getRange() = 0;
};

class Easy : public Difficulty {
public:
    int getMaxAttempts() { return 10; }
    int getRange() { return 50; }
};

class Medium : public Difficulty {
public:
    int getMaxAttempts() { return 7; }
    int getRange() { return 100; }
};

class Hard : public Difficulty {
public:
    int getMaxAttempts() { return 5; }
    int getRange() { return 200; }
};

// ================= NUMBER GENERATOR =================
class NumberGenerator {
public:
    static int generate(int range) {
        return rand() % range + 1;
    }
};

// ================= LEADERBOARD (FILE HANDLING) =================
class Leaderboard {
public:
    void saveScore(string name, int score) {
        ofstream file("leaderboard.txt", ios::app);
        file << name << " " << score << endl;
        file.close();
    }

    void display() {
        ifstream file("leaderboard.txt");
        string name;
        int score;

        cout << "\n🏆 Leaderboard:\n";
        while (file >> name >> score) {
            cout << name << " - " << score << endl;
        }
        file.close();
    }
};

// ================= GAME =================
class Game {
private:
    Player player;
    Difficulty* difficulty;
    int secretNumber;
    int attempts;

public:
    Game(string name, Difficulty* diff) : player(name), difficulty(diff) {
        attempts = 0;
        secretNumber = NumberGenerator::generate(diff->getRange());
    }

    void play() {
        int guess;
        int maxAttempts = difficulty->getMaxAttempts();
        int score = 100;

        cout << "\n🎯 Guess number between 1 and " << difficulty->getRange() << endl;

        while (attempts < maxAttempts) {
            cout << "Enter guess: ";
            cin >> guess;
            attempts++;

            if (guess == secretNumber) {
                cout << "✅ Correct!\n";
                player.addScore(score);
                cout << "Score: " << player.getScore() << endl;
                return;
            }
            else if (guess < secretNumber) {
                cout << "Too low!\n";
            }
            else {
                cout << "Too high!\n";
            }

            score -= 10;
        }

        cout << "❌ Game Over! Number was: " << secretNumber << endl;
    }

    Player getPlayer() { return player; }
};

// ================= MAIN =================
int main() {
    srand(time(0));

    string name;
    int choice;

    cout << "Enter your name: ";
    cin >> name;

    cout << "\nSelect Difficulty:\n1. Easy\n2. Medium\n3. Hard\nChoice: ";
    cin >> choice;

    Difficulty* diff;

    if (choice == 1) diff = new Easy();
    else if (choice == 2) diff = new Medium();
    else diff = new Hard();

    Game game(name, diff);
    game.play();

    Leaderboard lb;
    lb.saveScore(game.getPlayer().getName(), game.getPlayer().getScore());
    lb.display();

    delete diff;
    return 0;
}
