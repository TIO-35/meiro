#include "DxLib.h"
#include "Maze.h"

static const int tileSize = 24;

void DrawMaze(const Maze& maze)
{
    for (int y = 0; y < maze.GetHeight(); y++)
    {
        for (int x = 0; x < maze.GetWidth(); x++)
        {
            int color;
            switch (maze.GetTile(x, y).type)
            {
            case WALL:  color = GetColor(40, 40, 40); break;
            case ROAD:  color = GetColor(255, 255, 255); break;
            case ROOT:color = GetColor(255, 0, 100); break;
            case START: color = GetColor(0, 255, 0); break;
            case GOAL:  color = GetColor(255, 255, 0); break;
            default:    color = GetColor(255, 0, 255);
            }

            DrawBox(x * tileSize, y * tileSize, (x + 1) * tileSize, (y + 1) * tileSize, color, TRUE);

        }
    }
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    ChangeWindowMode(TRUE);
    SetGraphMode(840, 620, 32);
    DxLib_Init();
    SetDrawScreen(DX_SCREEN_BACK);

    Maze maze(35, 25);
    SearchAlgo algo = SEARCH_BFS;

    bool prevSta = false;
    bool prevRes = false;

    while (ProcessMessage() == 0)
    {
        ClearDrawScreen();

        char key[256];
        GetHitKeyStateAll(key);

        bool nowSta = key[KEY_INPUT_S];
        bool nowRes = key[KEY_INPUT_R];

        if (!maze.Searching()) {
            if (key[KEY_INPUT_B]) algo = SEARCH_BFS;
            if (key[KEY_INPUT_D]) algo = SEARCH_DIK;
        }

        if (nowSta && !prevSta)
        {
            maze.InitSearch(algo);
        }

        if (nowRes && !prevRes)
        {
            maze.Regenerate();
        }

        prevSta = nowSta;
        prevRes = nowRes;

        if (maze.Searching())
        {
            maze.StepSearch();
        }

        DrawMaze(maze);

        unsigned int color = GetColor(255, 255, 255);
        if (algo == SEARCH_BFS) DrawString(10, 10, "BFS", color);
        if (algo == SEARCH_DIK) DrawString(10, 10, "ダイクストラ", color);

        ScreenFlip();
    }
    DxLib_End();
    return 0;
}

