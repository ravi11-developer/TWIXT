#include "../Header/TwixtGame.h"
#include <bits/stdc++.h>
#include <iostream>

using namespace std;

TwixtGame::TwixtGame() : board(), currentPlayer(Player::red) {}

void TwixtGame::run()
{
    while (true)
    {
        board.display();
        if (currentPlayer == Player::red)
            cout << "Red's turn (Top-to-Bottom alpha_num). ";
        else
            cout << "Blue's turn (Left-to-Right alpha_num). ";

        Point p;
        bool moveIsValid = false;
        while (!moveIsValid)
        {
            try
            {
                p = input();
                if (board.place(p, currentPlayer))
                {
                    moveIsValid = true;
                }
                else
                {
                    cout << "That spot is already taken. Try again: ";
                }
            }
            catch (const exception &e)
            {
                cout << "Invalid input (" << e.what() << "). Try again (e.g., 'a1', 'd5'): ";
            }
        }

        board.update(p, currentPlayer);
        if (winningCheck())
        {
            board.display();
            if (currentPlayer == Player::red)
                cout << "\n*** RED WINS! ***\n";
            else
                cout << "\n*** BLUE WINS! ***\n";
            break;
        }
        switchPlayer();
    }
}

void TwixtGame::switchPlayer()
{
    currentPlayer = (currentPlayer == Player::red) ? Player::blue : Player::red;
}

Point TwixtGame::input() const
{
    string input_str;
    cin >> input_str;
    return parse(input_str);
}

Point TwixtGame::parse(const string &s) const
{
    if (s.length() < 2)
        throw runtime_error("Input too short");
    int col = tolower(s[0]) - 'a';
    int row = -1;
    try
    {
        row = stoi(s.substr(1)) - 1;
    }
    catch (...)
    {
        throw runtime_error("Invalid row number");
    }
    if (row < 0 || row >= boardSize || col < 0 || col >= boardSize)
        throw runtime_error("Move out of bounds");
    return {row, col};
}

bool TwixtGame::winningCheck() const
{
    auto graph = board.graph(currentPlayer);
    queue<Point> q;
    set<Point> visited;

    if (currentPlayer == Player::red)
    {
        for (int c = 0; c < boardSize; ++c)
        {
            if (board.location({0, c}) == Player::red)
            {
                Point start{0, c};
                q.push(start);
                visited.insert(start);
            }
        }
    }
    else
    {
        for (int r = 0; r < boardSize; ++r)
        {
            if (board.location({r, 0}) == Player::blue)
            {
                Point start{r, 0};
                q.push(start);
                visited.insert(start);
            }
        }
    }

    while (!q.empty())
    {
        Point cur = q.front();
        q.pop();
        if (currentPlayer == Player::red && cur.r == boardSize - 1)
            return true;
        if (currentPlayer == Player::blue && cur.c == boardSize - 1)
            return true;

        if (graph.count(cur))
        {
            for (const auto &nb : graph.at(cur))
            {
                if (visited.find(nb) == visited.end())
                {
                    visited.insert(nb);
                    q.push(nb);
                }
            }
        }
    }
    return false;
}

