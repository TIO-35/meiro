#include "Maze.h"
#include <cstdlib>
#include <ctime>
#include <climits>
#include <iostream>
#include <functional>



namespace
{
    static const int dx[4] = { 1, -1, 0, 0 };
    static const int dy[4] = { 0, 0, 1, -1 };
}

Maze::Maze(int w, int h)
    : w(w), h(h),
    q_(CheckPlace())
{
    srand((unsigned int)time(NULL));
    Regenerate();
}

void Maze::Regenerate()
{
    GenerateDig();

    Pos s = FindRoadTail();
    Pos g = FindRoadTail();

    start_x = 1;
    start_y = 1;
    goal_x = g.x;
    goal_y = g.y;

    cells_[start_y][start_x].type = START;
    cells_[goal_y][goal_x].type = GOAL;

    while (!Queue_.empty()) Queue_.pop();
    while (!q_.empty()) q_.pop();

    Searching_ = false;
    goalFound_ = false;
}


void Maze::GenerateDig()
{
    cells_.assign(h, std::vector<Tile>(w));

    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            cells_[y][x].type = WALL;
            cells_[y][x].parent = { -1, -1 };
            cells_[y][x].Range = 0;
            cells_[y][x].WalkedOrder = -1;
            cells_[y][x].Stop = false;

            //セルごとに異なるコストを設定（1～10）
            cells_[y][x].Number = 1 + (rand() % 10);
        }
    }

    std::function<void(int, int)> dig = [&](int x, int y)
        {
            cells_[y][x].type = ROAD;

            int dir[4] = { 0, 1, 2, 3 };
            for (int i = 3; i > 0; i--)
                std::swap(dir[i], dir[rand() % (i + 1)]);

            for (int i = 0; i < 4; i++)
            {
                int nx = x + dx[dir[i]] * 2;
                int ny = y + dy[dir[i]] * 2;

                if (!Inside(nx, ny)) continue;
                if (cells_[ny][nx].type != WALL) continue;

                // 移動先への通路も掘る
                cells_[y + dy[dir[i]]][x + dx[dir[i]]].type = ROAD;
                dig(nx, ny);
            }
        };

    dig(1, 1);
}


void Maze::InitSearch(SearchAlgo algo)
{
    currentAlgo_ = algo;
    Searching_ = true;
    goalFound_ = false;
    WalkedCounter_ = 0;


    while (!q_.empty()) q_.pop();
    while (!Queue_.empty()) Queue_.pop();

    // 全セルを未探索状態に初期化
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            cells_[y][x].Range = INT_MAX;
            cells_[y][x].WalkedOrder = -1;
            cells_[y][x].Stop = false;

            if (cells_[y][x].type == ROOT) {
                cells_[y][x].type = ROAD;
            }
            if (cells_[y][x].type == PATH) {
                cells_[y][x].type = ROAD;
            }
        }
    }

    // アルゴリズムごとにキューを初期化
    if (algo == SEARCH_BFS) {
        Queue_.push({ start_x, start_y, 0 });
    }
    else {
        q_.push({ start_x, start_y, 0 });
    }
}


bool Maze::StepSearch()
{
    if (currentAlgo_ == SEARCH_BFS)
    {
        if (Queue_.empty()) {
            Searching_ = false;
            return false;
        }

        Place cur = Queue_.front();
        Queue_.pop();

        Tile& current = cells_[cur.y][cur.x];

        if (current.Stop) return false;

        current.Stop = true;
        current.WalkedOrder = WalkedCounter_++;

        // ゴール到達判定
        if (cur.x == goal_x && cur.y == goal_y)
        {
            // 親をたどって経路を記録
            Pos p = { goal_x, goal_y };
            while (!(p.x == start_x && p.y == start_y))
            {
                if (cells_[p.y][p.x].type != GOAL) {
                    cells_[p.y][p.x].type = PATH;
                }
                p = cells_[p.y][p.x].parent;
            }
            Searching_ = false;
            goalFound_ = true;
            return true;
        }


        for (int i = 0; i < 4; i++) {
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];

            if (!Inside(nx, ny) || cells_[ny][nx].type == WALL) continue;

            Tile& next = cells_[ny][nx];
            if (next.Stop) continue;

            int newDist = current.Range + 1;

            if (newDist < next.Range) {
                next.Range = newDist;
                next.parent = { cur.x, cur.y };

                if (next.type == ROAD) {
                    next.type = ROOT;
                }

                Queue_.push({ nx, ny, 0 });
            }
        }
        return false;
    }
    else
    {
        if (q_.empty()) {
            Searching_ = false;
            return false;
        }

        Place cur = q_.top();
        q_.pop();

        Tile& current = cells_[cur.y][cur.x];

        // 既に確定済みならスキップ
        if (current.Stop) return false;

        current.Stop = true;
        current.WalkedOrder = WalkedCounter_++;

        // ゴール到達判定
        if (cur.x == goal_x && cur.y == goal_y)
        {
            // 親をたどって経路を記録
            Pos p = { goal_x, goal_y };
            while (!(p.x == start_x && p.y == start_y))
            {
                if (cells_[p.y][p.x].type != GOAL) {
                    cells_[p.y][p.x].type = PATH;
                }
                p = cells_[p.y][p.x].parent;
            }
            Searching_ = false;
            goalFound_ = true;
            return true;
        }

        // 隣接セルを探索
        for (int i = 0; i < 4; i++) {
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];

            if (!Inside(nx, ny) || cells_[ny][nx].type == WALL) continue;

            Tile& next = cells_[ny][nx];
            if (next.Stop) continue;

            int Weight = next.Number;
            int newDist = current.Range + Weight;

            int checkDist = newDist;

            if (checkDist < next.Range) {
                next.Range = checkDist;  
                next.parent = { cur.x, cur.y };

                if (next.type == ROAD) {
                    next.type = ROOT;
                }

                q_.push({ nx, ny, checkDist });
            }
        }
        return false;
    }
}


bool Maze::Inside(int x, int y) const
{
    return x >= 0 && y >= 0 && x < w && y < h;
}


Pos Maze::FindRoadTail()
{
    while (true)
    {
        int x = rand() % w;
        int y = rand() % h;

        if (cells_[y][x].type == ROAD)
            return { x, y };
    }
}


bool Maze::IsWall(int x, int y) const
{
    return x < 0 || y < 0 || x >= w || y >= h
        || cells_[y][x].type == WALL;
}

