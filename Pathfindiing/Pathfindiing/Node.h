#include "raylib.h"
#include <string>

struct Node
{
    int row, col;
    Vector2 position;
    float size; // NODE_SIZE x NODE_SIZE
    Color outlineColor = { 50, 32, 55, 255 };
    Color fillColor = { 16,9,19, 255 }; // default for all blocked nodes
    bool blocked = false;
    bool startEnd = false;
    Node* parent = nullptr; // the node that led to this node in the path finding
    int step = -1;

    bool visited; // whether we have visited this node in this current path finding or not

    bool drawn = false;

    std::string text = "";

    // row, col, position, size
    Node (int r, int c, Vector2 pos, float s)
    {
        row = r;
        col = c;
        position = pos;
        size = s;
        visited = false;
        drawn = false;
    }



    void DrawPath (int num)
    {
        DrawRectangle (position.x, position.y, size, size, fillColor);

        int textHeight = 20;
        int textWidth = MeasureText(std::to_string(num).c_str(), textHeight);

        DrawText(std::to_string(num).c_str(),
            position.x + size / 2 - textWidth / 2,
            position.y + size / 2 - textHeight / 2,
            textHeight,
            BLACK);
    }


    void Draw ()
    {
        if (blocked || startEnd)
            DrawRectangle (position.x, position.y, size, size, fillColor);

        DrawRectangleLines (position.x, position.y, size, size, outlineColor);

        if (!startEnd && step != -1)
            text = std::to_string(step);


        int textHeight = 20; // Font Size ~ Text Height
        int textWidth = MeasureText(text.c_str(), textHeight); // text width

        DrawText (text.c_str(), 
                  position.x + size / 2 - textWidth / 2, 
                  position.y + size / 2 - textHeight / 2, 
                  textHeight, 
                  BLACK);
    }
};