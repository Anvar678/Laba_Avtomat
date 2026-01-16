#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <wx/statline.h>
#include <wx/numdlg.h>
#include <wx/filedlg.h>

#include <algorithm>
#include <fstream>
#include <sstream>

#include "myVec.cpp"
#include "DynPiece.cpp"
#include "DrawCanvas.cpp"
#include "Solver.cpp"
#include "ColorLegendPanel.cpp"

// Публичные поля убрать 

class MainFrame : public wxFrame
{
public:
    // Родитель, ID, текст, позиция, размер
    MainFrame() : wxFrame(NULL, wxID_ANY, "Я рюкзак я рюкзак", wxDefaultPosition, wxSize(1000, 520))
    {
        //все лежит в нем
        wxBoxSizer* main = new wxBoxSizer(wxHORIZONTAL);

        //все что слева в нем
        wxBoxSizer* left = new wxBoxSizer(wxVERTICAL);

        left->Add(new wxStaticText(this, wxID_ANY, "1) Настройка поля и числа фигур"), 0, wxALL, 6);
        wxButton* cfgBtn = new wxButton(this, wxID_ANY, "Настроить поле");
        left->Add(cfgBtn, 0, wxALL | wxEXPAND, 6);
        Bind(wxEVT_BUTTON, &MainFrame::OnConfigure, this, cfgBtn->GetId());

        left->Add(new wxStaticLine(this), 0, wxEXPAND | wxALL, 6);
        infoLabel = new wxStaticText(this, wxID_ANY, "Поле: - x -    Фигур: -");
        left->Add(infoLabel, 0, wxALL, 6);

        left->Add(new wxStaticLine(this), 0, wxEXPAND | wxALL, 6);
        left->Add(new wxStaticText(this, wxID_ANY, "2) Рисуйте фигуру (Ctrl+клик = цена)"), 0, wxALL, 6);

        wxButton* nextBtn = new wxButton(this, wxID_ANY, "Сохранить фигуру");
        left->Add(nextBtn, 0, wxALL | wxEXPAND, 6);
        Bind(wxEVT_BUTTON, &MainFrame::OnNextPiece, this, nextBtn->GetId());

        wxButton* clearBtn = new wxButton(this, wxID_ANY, "Очистить текущую");
        left->Add(clearBtn, 0, wxALL | wxEXPAND, 6);
        Bind(wxEVT_BUTTON, &MainFrame::OnClearCurrent, this, clearBtn->GetId());

        left->Add(new wxStaticLine(this), 0, wxEXPAND | wxALL, 6);
        left->Add(new wxStaticText(this, wxID_ANY, "3) Работа с файлами"), 0, wxALL, 6);

        wxButton* saveFileBtn = new wxButton(this, wxID_ANY, "Сохранить в файл");
        left->Add(saveFileBtn, 0, wxALL | wxEXPAND, 6);
        Bind(wxEVT_BUTTON, &MainFrame::OnSaveToFile, this, saveFileBtn->GetId());

        wxButton* loadFileBtn = new wxButton(this, wxID_ANY, "Загрузить фигуру");
        left->Add(loadFileBtn, 0, wxALL | wxEXPAND, 6);
        Bind(wxEVT_BUTTON, &MainFrame::OnLoadFromFile, this, loadFileBtn->GetId());

        wxButton* loadAllBtn = new wxButton(this, wxID_ANY, "Загрузить все");
        left->Add(loadAllBtn, 0, wxALL | wxEXPAND, 6);
        Bind(wxEVT_BUTTON, &MainFrame::OnLoadAll, this, loadAllBtn->GetId());

        left->Add(new wxStaticLine(this), 0, wxEXPAND | wxALL, 6);
        wxButton* solveBtn = new wxButton(this, wxID_ANY, "Решить задачу");
        left->Add(solveBtn, 0, wxALL | wxEXPAND, 6);
        Bind(wxEVT_BUTTON, &MainFrame::OnSolve, this, solveBtn->GetId());

        left->Add(new wxStaticLine(this), 0, wxEXPAND | wxALL, 6);
        piecesLabel = new wxStaticText(this, wxID_ANY, "Собрано фигур: 0 / 0");
        left->Add(piecesLabel, 0, wxALL, 6);

        squareLabel = new wxStaticText(this, wxID_ANY, "Площадь: 0/0");
        left->Add(squareLabel, 0, wxALL, 6);

        costLabel = new wxStaticText(this, wxID_ANY, "Цена: 0/0");
        left->Add(costLabel, 0, wxALL, 6);

        main->Add(left, 0, wxALL | wxEXPAND, 8);

        wxBoxSizer* right = new wxBoxSizer(wxHORIZONTAL);

        wxBoxSizer* center = new wxBoxSizer(wxVERTICAL);
        center->Add(new wxStaticText(this, wxID_ANY, "Редактор (слева) и Результат (справа)"), 0, wxALL, 6);

        wxBoxSizer* canvases = new wxBoxSizer(wxHORIZONTAL);
        editor = new DrawCanvas(this);
        result = new DrawCanvas(this);
        canvases->Add(editor, 1, wxEXPAND | wxALL, 6);
        canvases->Add(result, 1, wxEXPAND | wxALL, 6);

        center->Add(canvases, 1, wxEXPAND | wxALL, 6);
        right->Add(center, 1, wxEXPAND);

        // Добавляем цветовую шкалу справа
        colorLegend = new ColorLegendPanel(this);
        right->Add(colorLegend, 0, wxEXPAND | wxALL, 6);

        main->Add(right, 1, wxEXPAND | wxALL, 8);

        SetSizer(main);
        Centre();

        BW = 3; BH = 4; totalPieces = 0; collected = 0;
        UpdateInfo();
        UpdateStats();
        editor->SetGridSize(BW, BH);
        result->SetGridSize(BW, BH);
    }

private:
    DrawCanvas* editor;
    DrawCanvas* result;
    ColorLegendPanel* colorLegend;
    wxStaticText* infoLabel;
    wxStaticText* piecesLabel;
    wxStaticText* squareLabel;
    wxStaticText* costLabel;

    int BW, BH;
    int totalPieces;
    int collected;
    myVec<DynPiece> collectedPieces;

    // Обнова в лейблах слева
    void UpdateInfo()
    {
        infoLabel->SetLabel(wxString::Format("Поле: %d x %d    Фигур (итого): %d", BW, BH, totalPieces));
        piecesLabel->SetLabel(wxString::Format("Собрано фигур: %d / %d", collected, totalPieces));
    }

    void UpdateStats()
    {
        squareLabel->SetLabel("Площадь: 0/0");
        costLabel->SetLabel("Цена: 0/0");
    }

    void OnConfigure(wxCommandEvent&)
    {
        long w = BW, h = BH, cnt = totalPieces;

        // Взять числа с кнопок 
        if ((w = wxGetNumberFromUser("Ширина рюкзака (клеток)", "Ширина:", "Настройка поля", BW, 1, 100, this)) == -1) return;
        if ((h = wxGetNumberFromUser("Высота рюкзака (клеток)", "Высота:", "Настройка поля", BH, 1, 100, this)) == -1) return;
        if ((cnt = wxGetNumberFromUser("Число фигур для рисования", "Кол-во фигур:", "Настройка поля", totalPieces, 1, 100, this)) == -1) return;

        BW = (int)std::max(1L, std::min(50L, w)); // верхнее ограничение 50 и снизу на 1
        BH = (int)std::max(1L, std::min(50L, h));
        totalPieces = (int)std::max(1L, std::min(100L, cnt));
        collected = 0;
        collectedPieces.clear();

        editor->SetGridSize(BW, BH); // меняю размер холста
        result->SetGridSize(BW, BH);
        editor->ClearExternal();
        result->ClearExternal();
        editor->Clear();
        UpdateInfo();
        UpdateStats();
    }

    // переход на следующую фигуру
    void OnNextPiece(wxCommandEvent&)
    {
        if (totalPieces <= 0) { wxMessageBox("Сначала настройте поле и кол-во фигур.", "Info", wxOK | wxICON_INFORMATION); return; }
        if (collected >= totalPieces) { wxMessageBox("Все фигуры уже собраны.", "Info", wxOK | wxICON_INFORMATION); return; }
        DynPiece p = editor->GetCroppedPiece();
        if (p.w == 0 || p.h == 0) { wxMessageBox("Фигура пуста. Нарисуйте хотя бы одну заполненную клетку.", "Warning", wxOK | wxICON_WARNING); return; }
        collectedPieces.push_back(p);
        collected++;
        UpdateInfo();
        editor->Clear();
        if (collected == totalPieces) wxMessageBox("Все фигуры собраны. Нажмите 'Решить задачу'.", "Info", wxOK | wxICON_INFORMATION);
    }

    void OnClearCurrent(wxCommandEvent&) { editor->Clear(); }

    // Сохранить текущую фигуру в файл
    void OnSaveToFile(wxCommandEvent&)
    {
        DynPiece p = editor->GetCroppedPiece();
        if (p.w == 0 || p.h == 0)
        {
            wxMessageBox("Фигура пуста. Нарисуйте хотя бы одну заполненную клетку.", "Warning", wxOK | wxICON_WARNING);
            return;
        }

        wxFileDialog saveDialog(this, "Сохранить фигуру", "", "",
            "Matrix files (*.mtrxx)|*.mtrxx", wxFD_SAVE | wxFD_OVERWRITE_PROMPT);

        if (saveDialog.ShowModal() == wxID_CANCEL) return;

        if (!p.SaveToFile(saveDialog.GetPath()))
        {
            wxMessageBox("Ошибка при сохранении файла.", "Error", wxOK | wxICON_ERROR);
            return;
        }

        wxMessageBox("Фигура успешно сохранена в файл.", "Success", wxOK | wxICON_INFORMATION);
    }

    // Загрузить фигуру из файла
    void OnLoadFromFile(wxCommandEvent&)
    {
        wxFileDialog loadDialog(this, "Загрузить фигуру", "", "",
            "Matrix files (*.mtrxx)|*.mtrxx", wxFD_OPEN | wxFD_FILE_MUST_EXIST);

        if (loadDialog.ShowModal() == wxID_CANCEL) return;

        DynPiece p;
        if (!p.LoadFromFile(loadDialog.GetPath()))
        {
            wxMessageBox("Ошибка при загрузке файла или неверный формат.", "Error", wxOK | wxICON_ERROR);
            return;
        }

        editor->LoadPieceToCanvas(p);
        wxMessageBox("Фигура успешно загружена на холст.", "Success", wxOK | wxICON_INFORMATION);
    }

    // Загрузить все фигуры из файлов
    void OnLoadAll(wxCommandEvent&)
    {
        if (totalPieces <= 0)
        {
            wxMessageBox("Сначала настройте поле и кол-во фигур.", "Info", wxOK | wxICON_INFORMATION);
            return;
        }

        wxFileDialog loadDialog(this, "Выберите файлы с фигурами", "", "",
            "Matrix files (*.mtrxx)|*.mtrxx", wxFD_OPEN | wxFD_FILE_MUST_EXIST | wxFD_MULTIPLE);

        if (loadDialog.ShowModal() == wxID_CANCEL) return;

        wxArrayString paths;
        loadDialog.GetPaths(paths);

        int loaded = 0;
        int available = totalPieces - collected;

        for (size_t i = 0; i < paths.GetCount() && loaded < available; i++)
        {
            DynPiece p;
            if (p.LoadFromFile(paths[i]))
            {
                collectedPieces.push_back(p);
                collected++;
                loaded++;
            }
        }

        UpdateInfo();
        editor->Clear();

        if (loaded > 0)
        {
            wxMessageBox(wxString::Format("Загружено фигур: %d", loaded), "Success", wxOK | wxICON_INFORMATION);
            if (collected == totalPieces) wxMessageBox("Все фигуры собраны. Нажмите 'Решить задачу'.", "Info", wxOK | wxICON_INFORMATION);
        }
        else
        {
            wxMessageBox("Не удалось загрузить ни одной фигуры.", "Warning", wxOK | wxICON_WARNING);
        }
    }

    void OnSolve(wxCommandEvent&)
    {
        if (collected == 0) { wxMessageBox("Нет собранных фигур для решения.", "Error", wxOK | wxICON_ERROR); return; }

        // Считаем общую площадь и цену всех фигур
        int totalArea = 0, totalCost = 0;
        for (int i = 0; i < collectedPieces.size(); i++)
        {
            totalArea += collectedPieces[i].area();
            totalCost += collectedPieces[i].cost();
        }

        Solver s;
        s.Solve(BW, BH, collectedPieces);
        result->SetExternalGrid(s.bestOcc, s.bestPrices);

        // Обновляем статистику
        squareLabel->SetLabel(wxString::Format("Площадь: %d/%d", s.bestArea, totalArea));
        costLabel->SetLabel(wxString::Format("Цена: %d/%d", s.bestValue, totalCost));

        wxMessageBox(wxString::Format("Оптимум (сумма площадей): %d", s.bestValue), "Результат", wxOK | wxICON_INFORMATION);
    }
};

class App : public wxApp
{
public:
    bool OnInit() override
    {
        MainFrame* f = new MainFrame();
        f->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(App);
