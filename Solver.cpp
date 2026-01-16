#pragma once

#include "myVec.cpp"
#include "DynPiece.cpp"

#include <algorithm>

class Solver
{
public:
    int BW = 0, BH = 0;
    myVec<DynPiece> pieces;

    myVec<myVec<int>> bestOcc;
    myVec<myVec<int>> bestPrices;

    int bestValue = 0;
    int bestArea = 0;

    void Solve(int w, int h, const myVec<DynPiece>& ps)
    {
        BW = w; BH = h;
        pieces = ps;

        // большие/дорогие фигуры ставлю раньше
        std::sort(pieces.begin(), pieces.end(),
            [](const DynPiece& a, const DynPiece& b)
            {
                return a.cost() > b.cost();
            });

        bestValue = 0;
        bestArea = 0;

        bestOcc.assign(BH, myVec<int>(BW, 0));
        bestPrices.assign(BH, myVec<int>(BW, 0));

        myVec<int> suffix(pieces.size() + 1, 0);
        for (int i = (int)pieces.size() - 1; i >= 0; i--)
            suffix[i] = suffix[i + 1] + pieces[i].cost();

        myVec<myVec<int>> occ(BH, myVec<int>(BW, 0));
        myVec<myVec<int>> priceMap(BH, myVec<int>(BW, 0));

        dfs(0, 0, occ, priceMap, suffix);
    }

private:
    void record(const myVec<myVec<int>>& occ, const myVec<myVec<int>>& priceMap, int value)
    {
        bestValue = value;
        bestOcc = occ;
        bestPrices = priceMap;

        bestArea = 0;
        for (int y = 0; y < BH; y++)
            for (int x = 0; x < BW; x++)
                if (occ[y][x]) bestArea++;
    }

    bool can_place(const DynPiece& p, int X, int Y, const myVec<myVec<int>>& occ)
    {
        if (X < 0 || Y < 0) return false;
        if (X + p.w > BW) return false;
        if (Y + p.h > BH) return false;

        for (int y = 0; y < p.h; y++)
            for (int x = 0; x < p.w; x++)
                if (p.shape[y][x] && occ[Y + y][X + x])
                    return false;

        return true;
    }

    void place(const DynPiece& p, int X, int Y,
        myVec<myVec<int>>& occ,
        myVec<myVec<int>>& priceMap,
        int val)
    {
        for (int y = 0; y < p.h; y++)
            for (int x = 0; x < p.w; x++)
                if (p.shape[y][x])
                {
                    occ[Y + y][X + x] = val;
                    if (val > 0) priceMap[Y + y][X + x] = p.prices[y][x];
                    else priceMap[Y + y][X + x] = 0;
                }
    }

    void dfs(int idx, int cur,
        myVec<myVec<int>>& occ,
        myVec<myVec<int>>& priceMap,
        const myVec<int>& suffix)
    {
        if (idx == (int)pieces.size())
        {
            if (cur > bestValue) record(occ, priceMap, cur);
            return;
        }

        // Ветка уже заведомо не побьёт текущий bestValue
        if (cur + suffix[idx] <= bestValue) return;

        const DynPiece& p = pieces[idx];


        for (int y = 0; y + p.h <= BH; y++)
            for (int x = 0; x + p.w <= BW; x++)
            {
                if (!can_place(p, x, y, occ)) continue;

                place(p, x, y, occ, priceMap, idx + 1);
                dfs(idx + 1, cur + p.cost(), occ, priceMap, suffix);
                place(p, x, y, occ, priceMap, 0);
            }

        dfs(idx + 1, cur, occ, priceMap, suffix);
    }
};
