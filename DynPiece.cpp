#pragma once

#include "myVec.cpp"
#include <wx/wx.h>
#include <fstream>

class DynPiece
{
public:
    int w = 0;
    int h = 0;
    myVec<myVec<int>> shape; // shape[h][w]
    myVec<myVec<int>> prices; // prices[h][w] - цена клетки (0, 5, 10, 15, ...)

    DynPiece() : w(0), h(0) {}

    int cost() const
    {
        int s = 0;
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                if (shape[y][x])
                    s += (prices[y][x] > 0 ? prices[y][x] : 1);
        return s;
    }

    int area() const
    {
        int s = 0;
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                if (shape[y][x])
                    s++;
        return s;
    }

    // Сохранить фигуру в файл
    bool SaveToFile(const wxString& filename) const
    {
        std::ofstream out(filename.ToStdString());
        if (!out.is_open()) return false;

        out << w << " " << h << "\n";
        for (int y = 0; y < h; y++)
        {
            for (int x = 0; x < w; x++) out << shape[y][x] << " ";
            out << "\n";
        }
        for (int y = 0; y < h; y++)
        {
            for (int x = 0; x < w; x++) out << prices[y][x] << " ";
            out << "\n";
        }

        out.close();
        return true;
    }

    // Загрузить фигуру из файла
    bool LoadFromFile(const wxString& filename)
    {
        std::ifstream in(filename.ToStdString());
        if (!in.is_open()) return false;

        in >> w >> h;
        if (w <= 0 || h <= 0 || w > 12 || h > 12)
        {
            in.close();
            return false;
        }

        shape.assign(h, myVec<int>(w, 0));
        prices.assign(h, myVec<int>(w, 0));

        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                in >> shape[y][x];

        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++)
                in >> prices[y][x];

        in.close();
        return true;
    }
};
