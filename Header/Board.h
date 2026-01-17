
#include <array>
#include <map>
#include <vector>

using namespace std;
constexpr int boardSize = 24;

enum class Player
{
    none,
    red,
    blue
};

struct Point
{
    int r, c;
    bool operator==(const Point &other) const
    {
        return r == other.r && c == other.c;
    }
    bool operator<(const Point &other) const
    {
        if (r != other.r)
            return r < other.r;
        return c < other.c;
    }
};

struct Link
{
    Point p1, p2;
};

class Board
{
public:
    Board();

    bool place(const Point &p, Player player);
    void update(const Point &newPiece, Player player);
    void display() const;
    Player location(const Point &p) const;
    map<Point, vector<Point>> graph(Player player) const;

private:
    array<array<Player, boardSize>, boardSize> grid;
    vector<Link> links;

    static int orient(const Point &p, const Point &q, const Point &r);
    static bool segment(const Point &p, const Point &q, const Point &r);
    static bool intersect(const Link &l1, const Link &l2);
};
