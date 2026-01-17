#include "../Header/Board.h"
#include <bits/stdc++.h>
#include <iostream>

using namespace std;

Board::Board()
{
    for (int i = 0; i < boardSize; ++i)
    {
        for (int j = 0; j < boardSize; ++j)
        {
            grid[i][j] = Player::none;
        }
    }
}

bool Board::place(const Point &p, Player player)
{
    if (grid[p.r][p.c] == Player::none)
    {
        grid[p.r][p.c] = player;
        return true;
    }
    return false;
}

Player Board::location(const Point &p) const
{
    return grid[p.r][p.c];
}

void Board::update(const Point &newPiece, Player player)
{
    const int dr[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
    const int dc[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

    for (int i = 0; i < 8; ++i)
    {
        Point neighbor{newPiece.r + dr[i], newPiece.c + dc[i]};
        if (neighbor.r < 0 || neighbor.r >= boardSize || neighbor.c < 0 || neighbor.c >= boardSize)
            continue;

        if (grid[neighbor.r][neighbor.c] == player)
        {
            Link potential{{newPiece.r, newPiece.c}, {neighbor.r, neighbor.c}};
            bool crosses = false;
            for (const auto &existing : links)
            {
                if (intersect(potential, existing))
                {
                    crosses = true;
                    break;
                }
            }
            if (!crosses)
                links.push_back(potential);
        }
    }
}

void Board::display() const
{
    int displaySize = boardSize * 2 - 1;
    vector<string> buffer(displaySize, string(displaySize, ' '));

    for (int r = 0; r < boardSize; ++r)
    {
        for (int c = 0; c < boardSize; ++c)
        {
            buffer[r * 2][c * 2] = '.';
        }
    }

    for (const auto &link : links)
    {
        int r1 = link.p1.r * 2;
        int c1 = link.p1.c * 2;
        int r2 = link.p2.r * 2;
        int c2 = link.p2.c * 2;
        int midR = (r1 + r2) / 2;
        int midC = (c1 + c2) / 2;
        char linkChar = ((link.p1.r < link.p2.r) == (link.p1.c < link.p2.c)) ? '\\' : '/';
        buffer[midR][midC] = linkChar;
    }

    for (int r = 0; r < boardSize; ++r)
    {
        for (int c = 0; c < boardSize; ++c)
        {
            if (grid[r][c] != Player::none)
            {
                buffer[r * 2][c * 2] = (grid[r][c] == Player::red) ? 'R' : 'B';
            }
        }
    }

    cout << "\n  ";
    for (int c = 0; c < boardSize; ++c)
        cout << " " << (char)('a' + c);
    cout << "\n";

    for (int r = 0; r < displaySize; ++r)
    {
        if (r % 2 == 0)
            printf("%2d ", (r / 2) + 1);
        else
            cout << "   ";
        cout << buffer[r] << "\n";
    }
}

int Board::orient(const Point &p, const Point &q, const Point &r)
{
    long long val = (long long)(q.c - p.c) * (r.r - q.r) - (long long)(q.r - p.r) * (r.c - q.c);
    if (val == 0)
        return 0;
    return (val > 0) ? 1 : 2;
}

bool Board::segment(const Point &p, const Point &q, const Point &r)
{
    return (q.c <= max(p.c, r.c) && q.c >= min(p.c, r.c) && q.r <= max(p.r, r.r) && q.r >= min(p.r, r.r));
}

bool Board::intersect(const Link &l1, const Link &l2)
{
    Point p1 = l1.p1, q1 = l1.p2;
    Point p2 = l2.p1, q2 = l2.p2;

    if (p1 == p2 || p1 == q2 || q1 == p2 || q1 == q2)
        return false;

    int o1 = orient(p1, q1, p2);
    int o2 = orient(p1, q1, q2);
    int o3 = orient(p2, q2, p1);
    int o4 = orient(p2, q2, q1);

    if (o1 != 0 && o2 != 0 && o3 != 0 && o4 != 0 && o1 != o2 && o3 != o4)
        return true;

    if (o1 == 0 && segment(p1, p2, q1))
        return true;
    if (o2 == 0 && segment(p1, q2, q1))
        return true;
    if (o3 == 0 && segment(p2, p1, q2))
        return true;
    if (o4 == 0 && segment(p2, q1, q2))
        return true;

    return false;
}

map<Point, vector<Point>> Board::graph(Player player) const
{
    map<Point, vector<Point>> graph;
    for (const auto &link : links)
    {
        if (grid[link.p1.r][link.p1.c] == player)
        {
            graph[link.p1].push_back(link.p2);
            graph[link.p2].push_back(link.p1);
        }
    }
    return graph;
}