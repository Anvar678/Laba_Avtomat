#pragma once

#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <algorithm>

class ColorLegendPanel : public wxPanel
{
public:
    ColorLegendPanel(wxWindow* parent) : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(80, 300))
    {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        Bind(wxEVT_PAINT, &ColorLegendPanel::OnPaint, this);
    }

private:
    wxColour GetColorByPrice(int price)
    {
        if (price == 0) return wxColour(0, 0, 0);
        int i = std::min(255, price * 255 / 100); // плавный градиент
        return wxColour(i, i, 0);
    }

    void OnPaint(wxPaintEvent&)
    {
        wxAutoBufferedPaintDC dc(this);
        dc.Clear();
        int w, h; GetClientSize(&w, &h);

        // Рисуем шкалу с шагом 1 (0-100)
        int numSteps = 101; // 0, 1, 2, ..., 100
        int stepHeight = h / numSteps;

        for (int i = 0; i < numSteps; i++)
        {
            int price = i;
            int y = i * stepHeight;

            wxColour color = GetColorByPrice(price);
            dc.SetBrush(wxBrush(color));
            dc.SetPen(*wxBLACK_PEN);
            dc.DrawRectangle(0, y, w - 30, stepHeight);

            // Рисуем текст с ценой (каждые 10 единиц)
            if (price % 10 == 0)
            {
                wxString priceText = wxString::Format("%d", price);
                wxSize textSize = dc.GetTextExtent(priceText);
                dc.DrawText(priceText, w - 25, y + (stepHeight - textSize.GetHeight()) / 2);
            }
        }
    }
};
