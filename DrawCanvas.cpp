#pragma once

#include "myVec.cpp"
#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include "DynPiece.cpp"

class DrawCanvas : public wxPanel
{
public:
    DrawCanvas(wxWindow* parent) : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(300, 300))
    {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        Bind(wxEVT_PAINT, &DrawCanvas::OnPaint, this);
        Bind(wxEVT_LEFT_DOWN, &DrawCanvas::OnClick, this);
        currentPrice = 0;
    }

    // размер сетки
    void SetGridSize(int W, int H)
    {
        width = W; height = H;
        grid.assign(H, myVec<int>(W, 0));
        priceGrid.assign(H, myVec<int>(W, 0));
        Refresh();
    }

    void Clear()
    {
        for (auto& r : grid)
        {
            for (int i = 0; i < r.size(); i++)
                r[i] = 0;
        }
        for (auto& r : priceGrid)
        {
            for (int i = 0; i < r.size(); i++)
                r[i] = 0;
        }
        currentPrice = 0;
        Refresh();
    }

    // Минимальный прям-к вокруг фигурки 
    DynPiece GetCroppedPiece()
    {
        int minx = INT_MAX, miny = INT_MAX, maxx = -1, maxy = -1;
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++)
                if (grid[y][x])
                {
                    minx = std::min(minx, x);
                    miny = std::min(miny, y);
                    maxx = std::max(maxx, x);
                    maxy = std::max(maxy, y);
                }

        DynPiece p;
        if (maxx == -1) return p;

        p.w = maxx - minx + 1;
        p.h = maxy - miny + 1;
        p.shape.assign(p.h, myVec<int>(p.w, 0));
        p.prices.assign(p.h, myVec<int>(p.w, 0));

        for (int y = 0; y < p.h; y++)
            for (int x = 0; x < p.w; x++)
            {
                p.shape[y][x] = grid[miny + y][minx + x];
                p.prices[y][x] = priceGrid[miny + y][minx + x];
            }

        return p;
    }

    // Загрузка результата решения (копирование всех матриц)
    void SetExternalGrid(const myVec<myVec<int>>& g, const myVec<myVec<int>>& prices)
    {
        extGrid = g;
        extPriceGrid = prices;
        showExternal = true;
        Refresh();
    }

    // Включить холст на рисование снова
    void ClearExternal()
    {
        showExternal = false;
        Refresh();
    }

    // Загрузить фигуру на холст для редактирования
    void LoadPieceToCanvas(const DynPiece& p)
    {
        Clear();
        if (p.w == 0 || p.h == 0) return;
        if (p.w > width || p.h > height) return;

        for (int y = 0; y < p.h; y++)
            for (int x = 0; x < p.w; x++)
            {
                grid[y][x] = p.shape[y][x];
                priceGrid[y][x] = p.prices[y][x];
            }

        // Устанавливаем текущую цену из загруженной фигуры
        for (int y = 0; y < p.h; y++)
            for (int x = 0; x < p.w; x++)
                if (p.shape[y][x])
                {
                    currentPrice = p.prices[y][x];
                    Refresh();
                    return;
                }
        Refresh();
    }

private:
    int width = 0, height = 0;
    myVec<myVec<int>> grid; // то что рисует юзер
    myVec<myVec<int>> priceGrid; // цена клетки
    bool showExternal = false;
    myVec<myVec<int>> extGrid; // результат решения
    myVec<myVec<int>> extPriceGrid; // цены для результата
    int currentPrice; // Текущая цена для новых клеток

    // Получить цвет по цене (градиент от черного к желтому)
    wxColour GetColorByPrice(int price)
    {
        if (price == 0) return wxColour(0, 0, 0);
        int i = std::min(255, price * 255 / 100); // плавный градиент от 0 до 100
        return wxColour(i, i, 0);
    }

    // Рассчитать суммарную стоимость фигуры
    int CalculatePieceCost()
    {
        int totalCost = 0;
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++)
                if (grid[y][x])
                    totalCost += (priceGrid[y][x] > 0 ? priceGrid[y][x] : 1);
        return totalCost;
    }

    // перерисовка холста
    void OnPaint(wxPaintEvent&)
    {
        wxAutoBufferedPaintDC dc(this);
        dc.Clear();
        int w, h; GetClientSize(&w, &h);
        if (width <= 0 || height <= 0) return;
        int cellW = w / width;
        int cellH = h / height;

        // Массив цветов для контуров
        wxColour colors[] = {
            wxColour(255, 0, 0), wxColour(0, 0, 255), wxColour(0, 200, 0), wxColour(255, 140, 0),
            wxColour(138, 43, 226), wxColour(0, 200, 200), wxColour(255, 20, 147), wxColour(184, 134, 11),
        };

        // Закрашиваем клетки
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++)
            {
                wxRect r(x * cellW, y * cellH, cellW, cellH);
                dc.SetPen(*wxBLACK_PEN);
                if (showExternal)
                {
                    bool fill = (y < extGrid.size() && x < extGrid[0].size() && extGrid[y][x]);
                    if (fill)
                    {
                        int price = (y < extPriceGrid.size() && x < extPriceGrid[0].size()) ? extPriceGrid[y][x] : 0;
                        dc.SetBrush(wxBrush(GetColorByPrice(price)));
                    }
                    else dc.SetBrush(*wxWHITE_BRUSH);
                }
                else
                {
                    if (grid[y][x]) dc.SetBrush(wxBrush(GetColorByPrice(priceGrid[y][x])));
                    else dc.SetBrush(*wxWHITE_BRUSH);
                }
                dc.DrawRectangle(r);
            }

        // Рисуем стоимость фигуры НА РЕДАКТОРЕ (левый холст)
        if (!showExternal)
        {
            int pieceCost = CalculatePieceCost();
            if (pieceCost > 0)
            {
                // Находим первую заполненную клетку
                for (int y = 0; y < height; y++)
                {
                    for (int x = 0; x < width; x++)
                    {
                        if (grid[y][x])
                        {
                            // Рисуем текст с суммарной стоимостью
                            wxString costText = wxString::Format("%d", pieceCost);
                            dc.SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
                            dc.SetTextForeground(*wxWHITE);
                            wxSize textSize = dc.GetTextExtent(costText);
                            int textX = x * cellW + (cellW - textSize.GetWidth()) / 2;
                            int textY = y * cellH + (cellH - textSize.GetHeight()) / 2;
                            dc.DrawText(costText, textX, textY);
                            return; // Выводим только на первую клетку
                        }
                    }
                }
            }
            return;
        }

        // Рисуем контуры между фигурами (только для правого холста)
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++)
            {
                if (y >= extGrid.size() || x >= extGrid[0].size()) continue;
                int curPiece = extGrid[y][x];
                if (curPiece == 0) continue;

                dc.SetPen(wxPen(colors[(curPiece - 1) % 8], 3));

                int dx[4] = { 0, 1, 0, -1 };
                int dy[4] = { -1, 0, 1, 0 };

                // проверяю стороны клетки
                for (int dir = 0; dir < 4; ++dir)
                {
                    int nx = x + dx[dir], ny = y + dy[dir];
                    bool outside = nx < 0 || nx >= width || ny < 0 || ny >= height;
                    int neighPiece = (outside || ny >= extGrid.size() || nx >= extGrid[0].size()) ? 0 : extGrid[ny][nx];

                    // рисую линию, если сосед другая фигура/пустота
                    if (neighPiece != curPiece)
                    {
                        int x1 = x * cellW, y1 = y * cellH;
                        int x2 = x1 + cellW, y2 = y1 + cellH;
                        switch (dir)
                        {
                        case 0: dc.DrawLine(x1, y1, x2, y1); break;
                        case 1: dc.DrawLine(x2, y1, x2, y2); break;
                        case 2: dc.DrawLine(x1, y2, x2, y2); break;
                        case 3: dc.DrawLine(x1, y1, x1, y2); break;
                        }
                    }
                }
            }
    }

    // Получает коордианты, считает в какую клетку попал.
    void OnClick(wxMouseEvent& ev)
    {
        if (width <= 0 || height <= 0) return;
        int mx = ev.GetX(), my = ev.GetY();
        int w, h; GetClientSize(&w, &h);
        int cellW = w / width; int cellH = h / height;
        int x = mx / cellW, y = my / cellH;
        if (x < 0 || x >= width || y < 0 || y >= height) return;
        showExternal = false;

        //если зажат Ctrl - меняем цену/цвет у всех заполненных клеток
        if (ev.ControlDown())
        {
            if (grid[y][x])
            {
                int newPrice = priceGrid[y][x] + 5;
                if (newPrice > 100) newPrice = 0;

                // Обновляем все заполненные клетки
                for (int py = 0; py < height; py++)
                    for (int px = 0; px < width; px++)
                        if (grid[py][px]) priceGrid[py][px] = newPrice;

                currentPrice = newPrice;
            }
        }
        //если зажат Shift уменьшает цену у всех заполненных клеток
        else if (ev.ShiftDown())
        {
            if (grid[y][x])
            {
                int newPrice = priceGrid[y][x] - 5;
                if (newPrice < 0) newPrice = 100;

                // Обновляем все заполненные клетки
                for (int py = 0; py < height; py++)
                    for (int px = 0; px < width; px++)
                        if (grid[py][px]) priceGrid[py][px] = newPrice;

                currentPrice = newPrice;
            }
        }
        else
        {
            grid[y][x] = !grid[y][x];
            if (grid[y][x]) priceGrid[y][x] = currentPrice;
            else priceGrid[y][x] = 0;
        }
        Refresh();
    }
};
