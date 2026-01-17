#include "Board.h"
#include <string>
using namespace std;

class TwixtGame
{
public:
    TwixtGame();
    void run();

private:
    Board board;
    Player currentPlayer;

    void switchPlayer();
    Point input() const;
    Point parse(const string &s) const;
    bool winningCheck() const;
};

// #endif // TWIXT_GAME_H