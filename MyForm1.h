#pragma once
#include "BVPSolver.h"

namespace CMLab3 {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::Collections::Generic;
    using namespace ZedGraph;

    namespace SWF = System::Windows::Forms;

	/// <summary>
	/// Summary for MyForm
	/// </summary>
    ref class LabForm : public Form
    {
        // ── Controls ───────────────────────────────────────────
        TabControl^ tabCtrl;
        TabPage^ tabTest, ^ tabMain, ^ tabConv;

        // Test tab
        ZedGraphControl^ zgTest;   // u(x) vs v(x)
        ZedGraphControl^ zgTestErr;// error curve
        DataGridView^ dgvTest;
        RichTextBox^ rtbTest;

        // Main tab
        ZedGraphControl^ zgMain;
        ZedGraphControl^ zgMainErr;
        DataGridView^ dgvMain;
        RichTextBox^ rtbMain;

        // Top bar
        NumericUpDown^ nudN;
        Button^ btnSolve;
        SWF::Label^ lblStatus;
        CheckBox^ checkMixed;

    public:
        LabForm()
        {
            this->Text = L"Лаб. работа №3";
            this->Size = Drawing::Size(1600, 900);
            this->MinimumSize = Drawing::Size(1000, 700);
            this->Font = gcnew Drawing::Font("Segoe UI", 9.5f);
            this->BackColor = Color::FromArgb(240, 243, 250);

            BuildTabs();
            BuildTopBar();
        }

    private:
        // Создаёт Label для тёмной панели.
        // Вынесен в метод вместо лямбды — C++/CLI запрещает локальные лямбды в ref class.
        SWF::Label^ MakeBarLabel(String^ text, int x)
        {
            SWF::Label^ l = gcnew SWF::Label();
            l->Text = text;
            l->ForeColor = Color::White;
            l->Font = gcnew Drawing::Font("Segoe UI", 10.0f);
            l->Location = Point(x, 16);
            l->AutoSize = true;
            return l;
        }

        // ── Top bar ────────────────────────────────────────────
        void BuildTopBar()
        {
            Panel^ bar = gcnew Panel();
            bar->Dock = DockStyle::Top;
            bar->Height = 52;
            bar->BackColor = Color::FromArgb(33, 58, 105);
            bar->Padding = SWF::Padding(12, 0, 12, 0);

            SWF::Label^ lblTitle = MakeBarLabel(L"Вариант 1  |  n =", 14);
            bar->Controls->Add(lblTitle);

            nudN = gcnew NumericUpDown();
            nudN->Minimum = 4; nudN->Maximum = 200000; nudN->Value = 100;
            nudN->Location = Point(170, 13); nudN->Width = 90;
            nudN->Font = gcnew Drawing::Font("Segoe UI", 10.5f);
            bar->Controls->Add(nudN);

            btnSolve = gcnew Button();
            btnSolve->Text = L"▶  Решить";
            btnSolve->Location = Point(276, 10);
            btnSolve->Size = Drawing::Size(110, 32);
            btnSolve->Font = gcnew Drawing::Font("Segoe UI", 10.0f, FontStyle::Bold);
            btnSolve->BackColor = Color::FromArgb(67, 196, 99);
            btnSolve->ForeColor = Color::White;
            btnSolve->FlatStyle = FlatStyle::Flat;
            btnSolve->FlatAppearance->BorderSize = 0;
            btnSolve->Cursor = Cursors::Hand;
            btnSolve->Click += gcnew EventHandler(this, &LabForm::OnSolve);
            bar->Controls->Add(btnSolve);

            checkMixed = gcnew CheckBox();
            checkMixed->Text = L"Решать смешанную краевую задачу";
            checkMixed->Font = gcnew Drawing::Font("Segoe UI", 10.0f);
            checkMixed->ForeColor = Color::White;
            checkMixed->Location = Point(400, 13);
            checkMixed->AutoSize = true;

            bar->Controls->Add(checkMixed);

            lblStatus = gcnew SWF::Label();
            lblStatus->ForeColor = Color::FromArgb(180, 230, 180);
            lblStatus->Font = gcnew Drawing::Font("Segoe UI", 9.0f);
            lblStatus->Location = Point(1300, 18);
            lblStatus->AutoSize = true;
            lblStatus->Text = L"Введите n и нажмите «Решить»";
            bar->Controls->Add(lblStatus);

            this->Controls->Add(bar);
        }

        // ── Tabs ────────────────────────────────────────────────
        void BuildTabs()
        {
            tabCtrl = gcnew TabControl();
            tabCtrl->Dock = DockStyle::Fill;
            tabCtrl->Font = gcnew Drawing::Font("Segoe UI", 10.0f);

            tabTest = gcnew TabPage(L"I. Тестовая задача");
            tabMain = gcnew TabPage(L"II. Основная задача");

            BuildTestTab();
            BuildMainTab();

            tabCtrl->TabPages->Add(tabTest);
            tabCtrl->TabPages->Add(tabMain);
            this->Controls->Add(tabCtrl);
        }

        // helper: make a styled ZedGraphControl
        ZedGraphControl^ MakeZG(String^ title)
        {
            ZedGraphControl^ zg = gcnew ZedGraphControl();
            zg->Dock = DockStyle::Fill;
            zg->IsShowPointValues = true;
            zg->GraphPane->Title->Text = title;
            zg->GraphPane->Title->FontSpec->Size = 11.0f;
            zg->GraphPane->Title->FontSpec->IsBold = true;
            zg->GraphPane->Fill = gcnew Fill(Color::White, Color::FromArgb(235, 240, 252), 90.0f);
            zg->GraphPane->Chart->Fill = gcnew Fill(Color::FromArgb(250, 252, 255));
            zg->GraphPane->XAxis->Title->Text = "x";
            zg->GraphPane->XAxis->MajorGrid->IsVisible = true;
            zg->GraphPane->XAxis->MajorGrid->Color = Color::FromArgb(210, 215, 230);
            zg->GraphPane->YAxis->MajorGrid->IsVisible = true;
            zg->GraphPane->YAxis->MajorGrid->Color = Color::FromArgb(210, 215, 230);
            return zg;
        }

        // helper: make a styled DataGridView
        DataGridView^ MakeDGV()
        {
            DataGridView^ dg = gcnew DataGridView();
            dg->Dock = DockStyle::Fill;
            dg->ReadOnly = true;
            dg->AllowUserToAddRows = false;
            dg->AllowUserToResizeRows = false;
            dg->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dg->Font = gcnew Drawing::Font("Consolas", 8.5f);
            dg->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(50, 80, 140);
            dg->ColumnHeadersDefaultCellStyle->ForeColor = Color::White;
            dg->ColumnHeadersDefaultCellStyle->Font = gcnew Drawing::Font("Segoe UI", 9.0f, FontStyle::Bold);
            dg->EnableHeadersVisualStyles = false;
            dg->AlternatingRowsDefaultCellStyle->BackColor = Color::FromArgb(245, 248, 255);
            dg->BorderStyle = BorderStyle::None;
            dg->RowHeadersVisible = false;
            return dg;
        }

        // ── Test tab layout ─────────────────────────────────────
        void BuildTestTab()
        {
            // Main split: left info | right charts+table
            SplitContainer^ sc = gcnew SplitContainer();
            sc->Dock = DockStyle::Fill;
            sc->SplitterDistance = 340;
            sc->Panel1MinSize = 200;

            // LEFT: info RichTextBox
            rtbTest = gcnew RichTextBox();
            rtbTest->Dock = DockStyle::Fill;
            rtbTest->Font = gcnew Drawing::Font("Consolas", 9.5f);
            rtbTest->ReadOnly = true;
            rtbTest->BackColor = Color::FromArgb(244, 247, 255);
            rtbTest->BorderStyle = BorderStyle::None;
            rtbTest->Padding = SWF::Padding(8);
            sc->Panel1->Controls->Add(rtbTest);

            // RIGHT: top charts | bottom table
            SplitContainer^ scR = gcnew SplitContainer();
            scR->Dock = DockStyle::Fill;
            scR->Orientation = Orientation::Horizontal;
            scR->SplitterDistance = 320;

            // Charts side by side
            SplitContainer^ scCharts = gcnew SplitContainer();
            scCharts->Dock = DockStyle::Fill;

            zgTest = MakeZG(L"Аналитическое u(x) и численное v(x)");
            zgTestErr = MakeZG(L"Погрешность u(xᵢ) − v(xᵢ)");
            scCharts->Panel1->Controls->Add(zgTest);
            scCharts->Panel2->Controls->Add(zgTestErr);
            scR->Panel1->Controls->Add(scCharts);

            // Table
            dgvTest = MakeDGV();
            scR->Panel2->Controls->Add(dgvTest);

            sc->Panel2->Controls->Add(scR);
            tabTest->Controls->Add(sc);
        }

        // ── Main tab layout ─────────────────────────────────────
        void BuildMainTab()
        {
            SplitContainer^ sc = gcnew SplitContainer();
            sc->Dock = DockStyle::Fill; sc->SplitterDistance = 340;

            rtbMain = gcnew RichTextBox();
            rtbMain->Dock = DockStyle::Fill;
            rtbMain->Font = gcnew Drawing::Font("Consolas", 9.5f);
            rtbMain->ReadOnly = true;
            rtbMain->BackColor = Color::FromArgb(244, 247, 255);
            rtbMain->BorderStyle = BorderStyle::None;
            rtbMain->Padding = SWF::Padding(8);
            sc->Panel1->Controls->Add(rtbMain);

            SplitContainer^ scR = gcnew SplitContainer();
            scR->Dock = DockStyle::Fill; scR->Orientation = Orientation::Horizontal;
            scR->SplitterDistance = 320;

            SplitContainer^ scCharts = gcnew SplitContainer();
            scCharts->Dock = DockStyle::Fill;

            zgMain = MakeZG(L"v(x) на сетке n  vs  v₂(x) на сетке 2n");
            zgMainErr = MakeZG(L"Разность v(xᵢ) − v₂(x₂ᵢ)");
            scCharts->Panel1->Controls->Add(zgMain);
            scCharts->Panel2->Controls->Add(zgMainErr);
            scR->Panel1->Controls->Add(scCharts);

            dgvMain = MakeDGV();
            scR->Panel2->Controls->Add(dgvMain);
            sc->Panel2->Controls->Add(scR);
            tabMain->Controls->Add(sc);
        }

        // ─────────────────────────────────────────────────────────
        // Кнопка «Решить»
        // ─────────────────────────────────────────────────────────
        void OnSolve(Object^ sender, EventArgs^ e)
        {
            int n = (int)nudN->Value;
            lblStatus->Text = L"Считаю...";
            Application::DoEvents();

            try {
                SolveResult rt = solveTest(n, checkMixed->Checked);
                SolveResult rm = solveMain(n, checkMixed->Checked);

                UpdateTestTab(rt);
                UpdateMainTab(rm);

                lblStatus->Text = String::Format(
                    L"Готово  |  n={0}  |  ε₁={1:G4}  |  ε₂={2:G4}",
                    n, rt.eps1, rm.eps2);
            }
            catch (std::exception& ex) {
                lblStatus->Text = L"Ошибка: " + gcnew String(ex.what());
            }
        }

        // ─────────────────────────────────────────────────────────
        // Заполнение вкладки «Тестовая задача»
        // ─────────────────────────────────────────────────────────
        void UpdateTestTab(const SolveResult& rt)
        {
            int n = rt.n;

            // ── Справка ──
            rtbTest->Clear();
            rtbTest->SelectionFont = gcnew Drawing::Font("Consolas", 9.5f, FontStyle::Bold);
            rtbTest->SelectionColor = Color::FromArgb(33, 58, 105);
            rtbTest->AppendText(L"ТЕСТОВАЯ ЗАДАЧА\r\n");
            rtbTest->AppendText(L"══════════════════════════════════\r\n");

            rtbTest->SelectionFont = gcnew Drawing::Font("Consolas", 9.0f);
            rtbTest->SelectionColor = Color::Black;
            rtbTest->AppendText(L"Вариант 1\r\n");
            rtbTest->AppendText(L"ξ = 0.4,  μ₁ = 0,  μ₂ = 1\r\n\r\n");
            if (checkMixed->Checked) {
                rtbTest->AppendText(L"Параметры смешанной краевой задачи:\r\n");
                rtbTest->AppendText(L"γ₁ = 1,  γ₂ = 1\r\n");
                rtbTest->AppendText(L"θ₁ = 1,  θ₂ = 0\r\n\r\n");
            }
            rtbTest->AppendText(L"Кусочно-постоянные коэффициенты\r\n");
            rtbTest->AppendText(L"(пределы в точке разрыва ξ):\r\n");
            rtbTest->AppendText(String::Format(L"  k₁* = {0:F4},  k₂* = {1:F4}\r\n", K1S, K2S));
            rtbTest->AppendText(String::Format(L"  q₁* = {0:F4},  q₂* = {1:F4}\r\n", Q1S, Q2S));
            rtbTest->AppendText(String::Format(L"  f₁* = {0:F4},  f₂* = {1:F6}\r\n\r\n", F1S, F2S));

            initAnalytic();
            rtbTest->SelectionFont = gcnew Drawing::Font("Consolas", 9.0f, FontStyle::Bold);
            rtbTest->SelectionColor = Color::FromArgb(0, 100, 0);
            rtbTest->AppendText(L"Аналитическое решение:\r\n");
            rtbTest->SelectionFont = gcnew Drawing::Font("Consolas", 9.0f);
            rtbTest->SelectionColor = Color::Black;
            rtbTest->AppendText(L"x ∈ [0, ξ]:\r\n");
            rtbTest->AppendText(String::Format(
                L"  u = {0:F6}·ch({1:F4}·x)\r\n"
                L"    + {2:F6}·sh({3:F4}·x)\r\n"
                L"    + {4:F6}\r\n\r\n",
                gAC.A1, gAC.a1, gAC.B1, gAC.a1, gAC.P1));
            rtbTest->AppendText(L"x ∈ (ξ, 1]:\r\n");
            rtbTest->AppendText(String::Format(
                L"  u = {0:F6}·ch({1:F4}·(x-ξ))\r\n"
                L"    + {2:F6}·sh({3:F4}·(x-ξ))\r\n"
                L"    + {4:F6}\r\n\r\n",
                gAC.A2, gAC.a2, gAC.B2, gAC.a2, gAC.P2));

            rtbTest->SelectionFont = gcnew Drawing::Font("Consolas", 9.5f, FontStyle::Bold);
            rtbTest->SelectionColor = Color::FromArgb(160, 0, 0);
            rtbTest->AppendText(L"── Справка ──\r\n");
            rtbTest->SelectionFont = gcnew Drawing::Font("Consolas", 9.5f);
            rtbTest->SelectionColor = Color::Black;
            rtbTest->AppendText(String::Format(
                L"Сетка: n = {0}\r\n"
                L"Заданная погрешность: ε = 5·10⁻⁷\r\n"
                L"Достигнутая погрешность:\r\n"
                L"  ε₁ = {1:E6}\r\n"
                L"Максимум в точке x = {2:F6}\r\n"
                L"  (узел i = {3})\r\n",
                n, rt.eps1, rt.maxX, rt.maxIdx));

            // ── График u(x) vs v(x) ──
            {
                auto pane = zgTest->GraphPane;
                pane->CurveList->Clear();

                // Downsample for large n
                int step = std::max(1, n / 500);
                int cnt = 0;
                for (int i = 0; i <= n; i += step) cnt++;

                PointPairList^ ppU = gcnew PointPairList();
                PointPairList^ ppV = gcnew PointPairList();
                for (int i = 0; i <= n; i += step) {
                    ppU->Add(rt.x[i], rt.u[i]);
                    ppV->Add(rt.x[i], rt.v[i]);
                }

                LineItem^ cu = pane->AddCurve(L"u(x) аналит.", ppU,
                    Color::FromArgb(220, 50, 50), SymbolType::None);
                LineItem^ cv = pane->AddCurve(L"v(x) числ.", ppV,
                    Color::FromArgb(30, 100, 200), SymbolType::None);
                cu->Line->Width = 2.5f;
                cv->Line->Width = 1.5f;
                cv->Line->Style = System::Drawing::Drawing2D::DashStyle::Dash;

                // xi vertical line
                double yMin = *std::min_element(rt.u.begin(), rt.u.end());
                double yMax = *std::max_element(rt.u.begin(), rt.u.end());
                PointPairList^ ppXi = gcnew PointPairList();
                ppXi->Add(XI, yMin - 0.05 * (yMax - yMin));
                ppXi->Add(XI, yMax + 0.05 * (yMax - yMin));
                LineItem^ cxi = pane->AddCurve(L"ξ=0.4", ppXi,
                    Color::FromArgb(150, 150, 0), SymbolType::None);
                cxi->Line->Width = 1.0f;
                cxi->Line->Style = System::Drawing::Drawing2D::DashStyle::DashDot;

                pane->AxisChange();
                zgTest->Invalidate();
            }

            // ── График погрешности ──
            {
                auto pane = zgTestErr->GraphPane;
                pane->CurveList->Clear();
                int step = std::max(1, n / 500);
                PointPairList^ ppE = gcnew PointPairList();
                for (int i = 0; i <= n; i += step)
                    ppE->Add(rt.x[i], rt.u[i] - rt.v[i]);
                LineItem^ ce = pane->AddCurve(L"u(xᵢ)−v(xᵢ)", ppE,
                    Color::FromArgb(180, 30, 180), SymbolType::None);
                ce->Line->Width = 1.5f;
                pane->AxisChange();
                zgTestErr->Invalidate();
            }

            // ── Таблица ──
            FillTestTable(rt);
        }

        void FillTestTable(const SolveResult& rt)
        {
            dgvTest->Columns->Clear();
            dgvTest->Rows->Clear();
            dgvTest->Columns->Add("idx", L"№ узла");
            dgvTest->Columns->Add("xi", L"xᵢ");
            dgvTest->Columns->Add("u", L"u(xᵢ)");
            dgvTest->Columns->Add("v", L"v(xᵢ)");
            dgvTest->Columns->Add("e", L"u−v");

            // Show at most ~200 rows
            int n = rt.n;
            int step = std::max(1, n / 200);
            for (int i = 0; i <= n; i += step) {
                double err = rt.u[i] - rt.v[i];
                dgvTest->Rows->Add(
                    i,
                    String::Format("{0:F6}", rt.x[i]),
                    String::Format("{0:F8}", rt.u[i]),
                    String::Format("{0:F8}", rt.v[i]),
                    String::Format("{0:E4}", err));
                // Highlight max error row
                if (i == rt.maxIdx) {
                    int r = dgvTest->Rows->Count - 1;
                    dgvTest->Rows[r]->DefaultCellStyle->BackColor = Color::FromArgb(255, 230, 230);
                    dgvTest->Rows[r]->DefaultCellStyle->Font =
                        gcnew Drawing::Font("Consolas", 8.5f, FontStyle::Bold);
                }
            }
        }

        // ─────────────────────────────────────────────────────────
        // Заполнение вкладки «Основная задача»
        // ─────────────────────────────────────────────────────────
        void UpdateMainTab(const SolveResult& rm)
        {
            int n = rm.n;

            rtbMain->Clear();
            rtbMain->SelectionFont = gcnew Drawing::Font("Consolas", 9.5f, FontStyle::Bold);
            rtbMain->SelectionColor = Color::FromArgb(33, 58, 105);
            rtbMain->AppendText(L"ОСНОВНАЯ ЗАДАЧА\r\n");
            rtbMain->AppendText(L"══════════════════════════════════\r\n");
            rtbMain->SelectionFont = gcnew Drawing::Font("Consolas", 9.0f);
            rtbMain->SelectionColor = Color::Black;
            rtbMain->AppendText(L"Вариант 1:\r\n");
            rtbMain->AppendText(L"  k₁(x)=x+1,  k₂(x)=x\r\n");
            rtbMain->AppendText(L"  q₁(x)=x,    q₂(x)=x²\r\n");
            rtbMain->AppendText(L"  f₁(x)=x,    f₂(x)=e⁻ˣ\r\n\r\n");
            if (checkMixed->Checked) {
                rtbMain->AppendText(L"Параметры смешанной краевой задачи:\r\n");
                rtbMain->AppendText(L"γ₁ = 1,  γ₂ = 1\r\n");
                rtbMain->AppendText(L"θ₁ = 1,  θ₂ = 0\r\n\r\n");
            }

            rtbMain->SelectionFont = gcnew Drawing::Font("Consolas", 9.5f, FontStyle::Bold);
            rtbMain->SelectionColor = Color::FromArgb(160, 0, 0);
            rtbMain->AppendText(L"── Справка ──\r\n");
            rtbMain->SelectionFont = gcnew Drawing::Font("Consolas", 9.5f);
            rtbMain->SelectionColor = Color::Black;
            rtbMain->AppendText(String::Format(
                L"Сетка: n = {0}\r\n"
                L"Заданная точность:  ε = 5·10⁻⁷\r\n"
                L"Достигнутая точность:\r\n"
                L"  ε₂ = {1:E6}\r\n"
                L"Максимум в точке x = {2:F6}\r\n"
                L"  (узел i = {3})\r\n",
                n, rm.eps2, rm.maxX, rm.maxIdx));

            // ── График v vs v2 ──
            {
                auto pane = zgMain->GraphPane;
                pane->CurveList->Clear();
                int step = std::max(1, n / 500);
                PointPairList^ ppV = gcnew PointPairList();
                PointPairList^ ppV2 = gcnew PointPairList();
                for (int i = 0; i <= n; i += step) {
                    ppV->Add(rm.x[i], rm.v[i]);
                    ppV2->Add(rm.x[i], rm.v2[i]);
                }
                LineItem^ cv = pane->AddCurve(L"v(x), n", ppV,
                    Color::FromArgb(30, 100, 200), SymbolType::None);
                LineItem^ cv2 = pane->AddCurve(L"v₂(x), 2n", ppV2,
                    Color::FromArgb(220, 80, 0), SymbolType::None);
                cv->Line->Width = 2.0f;
                cv2->Line->Width = 1.5f;
                cv2->Line->Style = System::Drawing::Drawing2D::DashStyle::Dash;

                double yMin = *std::min_element(rm.v.begin(), rm.v.end());
                double yMax = *std::max_element(rm.v.begin(), rm.v.end());
                PointPairList^ ppXi = gcnew PointPairList();
                ppXi->Add(XI, yMin); ppXi->Add(XI, yMax);
                LineItem^ cxi = pane->AddCurve(L"ξ", ppXi,
                    Color::FromArgb(150, 150, 0), SymbolType::None);
                cxi->Line->Width = 1.0f;
                cxi->Line->Style = System::Drawing::Drawing2D::DashStyle::DashDot;

                pane->AxisChange();
                zgMain->Invalidate();
            }

            // ── График разности ──
            {
                auto pane = zgMainErr->GraphPane;
                pane->CurveList->Clear();
                int step = std::max(1, n / 500);
                PointPairList^ ppE = gcnew PointPairList();
                for (int i = 0; i <= n; i += step)
                    ppE->Add(rm.x[i], rm.v[i] - rm.v2[i]);
                LineItem^ ce = pane->AddCurve(L"v(xᵢ)−v₂(x₂ᵢ)", ppE,
                    Color::FromArgb(180, 30, 180), SymbolType::None);
                ce->Line->Width = 1.5f;
                pane->AxisChange();
                zgMainErr->Invalidate();
            }

            // ── Таблица ──
            dgvMain->Columns->Clear(); dgvMain->Rows->Clear();
            dgvMain->Columns->Add("idx", "№");
            dgvMain->Columns->Add("xi", L"xᵢ");
            dgvMain->Columns->Add("v", L"v(xᵢ)");
            dgvMain->Columns->Add("v2", L"v₂(x₂ᵢ)");
            dgvMain->Columns->Add("e", L"v−v₂");

            int step = std::max(1, n / 200);
            for (int i = 0; i <= n; i += step) {
                double err = rm.v[i] - rm.v2[i];
                dgvMain->Rows->Add(
                    i,
                    String::Format("{0:F6}", rm.x[i]),
                    String::Format("{0:F8}", rm.v[i]),
                    String::Format("{0:F8}", rm.v2[i]),
                    String::Format("{0:E4}", err));
                if (i == rm.maxIdx) {
                    int r = dgvMain->Rows->Count - 1;
                    dgvMain->Rows[r]->DefaultCellStyle->BackColor = Color::FromArgb(255, 230, 200);
                    dgvMain->Rows[r]->DefaultCellStyle->Font =
                        gcnew Drawing::Font("Consolas", 8.5f, FontStyle::Bold);
                }
            }
        }
    };
}
