#pragma once
#define _USE_MATH_DEFINES
#include <vector>
#include <cmath>
#include <algorithm>
#include <functional>

static const double XI = 0.5;
static const double MU1 = 0.0;
static const double MU2 = 0.0;
static const double GAMMA1 = 2.0;
static const double GAMMA2 = 4.0;
static const double THETA1 = 2.0;
static const double THETA2 = 4.0;

// ── Коэффициенты основной задачи ──
static double k1(double x) { return (x + 1.0) * (x + 1.0); }
static double k2(double x) { return x * x; }
static double q1(double x) { return std::exp(-x) * std::sqrt(M_E); }
static double q2(double x) { return std::exp(-x) / std::sqrt(M_E); }
static double f1(double x) { return std::cos(M_PI * x); }
static double f2(double x) { return 1.0; }

static double kMain(double x) { return x <= XI ? k1(x) : k2(x); }
static double qMain(double x) { return x <= XI ? q1(x) : q2(x); }
static double fMain(double x) { return x <= XI ? f1(x) : f2(x); }

// ── Коэффициенты тестовой задачи (кусочно-постоянные = пределы в xi) ──
static const double K1S = k1(XI);
static const double K2S = k2(XI);
static const double Q1S = q1(XI);
static const double Q2S = q2(XI);
static const double F1S = f1(XI);
static const double F2S = f2(XI);

static double kTest(double x) { return x <= XI ? K1S : K2S; }
static double qTest(double x) { return x <= XI ? Q1S : Q2S; }
static double fTest(double x) { return x <= XI ? F1S : F2S; }

// ─────────────────────────────────────────────────────────────
// Аналитическое решение тестовой задачи
//
// На [0, xi]:  k1*u'' - q1*u = -f1  =>  u1 = A1*cosh(a1*x)+B1*sinh(a1*x)+P1
//              a1=sqrt(Q1S/K1S),  P1=F1S/Q1S
// На [xi, 1]: k2*u'' - q2*u = -f2  =>  u2 = A2*cosh(a2*s)+B2*sinh(a2*s)+P2
//              s=x-xi,  a2=sqrt(Q2S/K2S),  P2=F2S/Q2S
//
// Условия: u1(0)=mu1, u2(1-xi)=mu2, u1(xi)=u2(0), k1*u1'(xi)=k2*u2'(0)
// ─────────────────────────────────────────────────────────────

struct AnalyticCoeffs { double A1, B1, A2, B2, a1, a2, P1, P2; };
static AnalyticCoeffs gAC;
static bool gACinit = false;
static AnalyticCoeffs gAC_mixed;
static bool gAC_mixed_init = false;

static void initAnalyticDirichlet()
{
    if (gACinit) return;
    gACinit = true;
    double a1 = std::sqrt(Q1S / K1S);
    double a2 = std::sqrt(Q2S / K2S);
    double P1 = F1S / Q1S;
    double P2 = F2S / Q2S;

    double A1 = MU1 - P1;

    double xi = XI, L = 1.0 - xi;
    double ch1 = std::cosh(a1 * xi), sh1 = std::sinh(a1 * xi);
    double ch2 = std::cosh(a2 * L), sh2 = std::sinh(a2 * L);
    double ratio = K1S * a1 / (K2S * a2);

    double rhs = MU2 - P2 - A1 * ch1 * ch2 - (P1 - P2) * ch2 - ratio * A1 * sh1 * sh2;
    double coef = sh1 * ch2 + ratio * ch1 * sh2;
    double B1 = rhs / coef;

    double A2 = A1 * ch1 + B1 * sh1 + P1 - P2;
    double B2 = ratio * (A1 * sh1 + B1 * ch1);

    gAC = { A1,B1,A2,B2,a1,a2,P1,P2 };
}

static void initAnalyticMixed()
{
    if (gAC_mixed_init) return;
    gAC_mixed_init = true;

    double a1 = std::sqrt(Q1S / K1S);
    double a2 = std::sqrt(Q2S / K2S);
    double P1 = F1S / Q1S;
    double P2 = F2S / Q2S;

    double xi = XI, L = 1.0 - xi;
    double ch1 = std::cosh(a1 * xi), sh1 = std::sinh(a1 * xi);
    double ch2 = std::cosh(a2 * L), sh2 = std::sinh(a2 * L);
    double r = K1S * a1 / (K2S * a2);

    // Left BC: γ1*u1(0) - K1*u1'(0) = γ1*θ1
    //   u1(0) = A1 + P1,  u1'(0) = B1*a1
    //   γ1*(A1 + P1) - K1*a1*B1 = γ1*θ1
    //   γ1*A1 - K1*a1*B1 = γ1*(θ1 - P1)
    //   A1 = (θ1 - P1) + (K1*a1/γ1)*B1
    double c0 = THETA1 - P1;
    double c1 = K1S * a1 / GAMMA1;

    // Right BC: γ2*u2(L) + K2*u2'(L) = γ2*θ2
    //   u2(L) = A2*ch2 + B2*sh2 + P2
    //   u2'(L) = a2*(A2*sh2 + B2*ch2)
    //   A2*(γ2*ch2 + K2*a2*sh2) + B2*(γ2*sh2 + K2*a2*ch2) = γ2*(θ2 - P2)
    double U = GAMMA2 * ch2 + K2S * a2 * sh2;
    double V = GAMMA2 * sh2 + K2S * a2 * ch2;

    // A2 = A1*ch1 + B1*sh1 + P1 - P2
    // B2 = r*(A1*sh1 + B1*ch1)
    // Substitute A1 = c0 + c1*B1:
    //   A2 = (c0 + c1*B1)*ch1 + B1*sh1 + P1 - P2
    //      = c0*ch1 + P1 - P2 + (c1*ch1 + sh1)*B1
    //   B2 = r*((c0 + c1*B1)*sh1 + B1*ch1)
    //      = r*c0*sh1 + r*(c1*sh1 + ch1)*B1
    //
    // A2*U + B2*V = γ2*(θ2 - P2)
    //   (c0*ch1 + P1 - P2)*U + r*c0*sh1*V
    //   + B1*[(c1*ch1 + sh1)*U + r*(c1*sh1 + ch1)*V] = γ2*(θ2 - P2)

    double rhs = GAMMA2 * (THETA2 - P2) - (c0 * ch1 + P1 - P2) * U - r * c0 * sh1 * V;
    double coef = (c1 * ch1 + sh1) * U + r * (c1 * sh1 + ch1) * V;
    double B1 = rhs / coef;

    double A1 = c0 + c1 * B1;
    double A2 = A1 * ch1 + B1 * sh1 + P1 - P2;
    double B2 = r * (A1 * sh1 + B1 * ch1);

    gAC_mixed = { A1,B1,A2,B2,a1,a2,P1,P2 };
}

static double uAnalytic(double x, bool mixed = false)
{
    if (mixed) {
        initAnalyticMixed();
        auto& c = gAC_mixed;
        if (x <= XI) return c.A1 * std::cosh(c.a1 * x) + c.B1 * std::sinh(c.a1 * x) + c.P1;
        double s = x - XI;
        return c.A2 * std::cosh(c.a2 * s) + c.B2 * std::sinh(c.a2 * s) + c.P2;
    }
    initAnalyticDirichlet();
    auto& c = gAC;
    if (x <= XI) return c.A1 * std::cosh(c.a1 * x) + c.B1 * std::sinh(c.a1 * x) + c.P1;
    double s = x - XI;
    return c.A2 * std::cosh(c.a2 * s) + c.B2 * std::sinh(c.a2 * s) + c.P2;
}

// ─────────────────────────────────────────────────────────────
// Составное правило Симпсона с разбиением в точке разрыва
// ─────────────────────────────────────────────────────────────

static double integrate(std::function<double(double)> fn,
    double a, double b,
    int subPerSeg)
{
    // Split at XI if it falls strictly inside (a,b)
    std::vector<double> pts = { a };
    if (XI > a + 1e-7 && XI < b - 1e-7) pts.push_back(XI);
    pts.push_back(b);

    double result = 0.0;
    for (int s = 0; s + 1 < (int)pts.size(); s++) {
        double L = pts[s], R = pts[s + 1];
        int m = subPerSeg; if (m % 2) m++;
        double h = (R - L) / m;
        // Если левый конец сегмента совпадает с XI, мы интегрируем правее
        // разрыва. Коэффициенты определены через `x <= XI` => в самой точке
        // XI вернётся ЛЕВАЯ ветвь, что даёт постоянную относительную ошибку
        // ~ 1/(3·subPerSeg). Сдвигаем sample-точку внутрь сегмента.
        double fL = (std::abs(L - XI) < 1e-12) ? fn(L + h * 1e-9) : fn(L);
        double sum = fL + fn(R);
        for (int j = 1; j < m; j++)
            sum += (j % 2 == 0 ? 2.0 : 4.0) * fn(L + j * h);
        result += sum * h / 3.0;
    }
    return result;
}

// K_{i+1/2} = h / ∫_{x_i}^{x_{i+1}} dx/k(x)   (harmonic mean)
static double Khalf(double xl, double xr, double h,
    std::function<double(double)> k_fn)
{
    double inv = integrate([&](double x) { return 1.0 / k_fn(x); }, xl, xr, 200);
    return h / inv;
}

// ─────────────────────────────────────────────────────────────
// Построение разностной схемы методом баланса
// Узлы: x_i=i*h, i=0..n
// Полуузлы: x_{i±1/2}
//
// Для i=1..n-1:
//   -a_i*v_{i-1} + (a_i+c_i+d_i)*v_i - c_i*v_{i+1} = phi_i
//
//   a_i = K_{i-1/2}/h
//   c_i = K_{i+1/2}/h
//   d_i = ∫_{x_{i-1/2}}^{x_{i+1/2}} q(x)dx
//   phi_i = ∫_{x_{i-1/2}}^{x_{i+1/2}} f(x)dx
// ─────────────────────────────────────────────────────────────

struct Grid {
    int n;
    std::vector<double> x;
    std::vector<double> a, d, phi;  // scheme coefficients
};

static Grid buildGrid(int n,
    std::function<double(double)> k_fn,
    std::function<double(double)> q_fn,
    std::function<double(double)> f_fn)
{
    Grid g;
    g.n = n;
    double h = 1.0 / n;
    g.x.resize(n + 1);
    for (int i = 0; i <= n; i++) g.x[i] = i * h;

    // Precompute harmonic-mean K at half-nodes
    std::vector<double> Kh(n);
    for (int i = 0; i < n; i++) Kh[i] = Khalf(g.x[i], g.x[i + 1], h, k_fn);

    g.a.resize(n + 1, 0);
    g.d.resize(n + 1, 0); 
    g.phi.resize(n + 1, 0);

    g.d[0] = 1 / (0.5 * h) * integrate(q_fn, 0, 0.5 * h, 200);
    g.phi[0] = 1 / (0.5 * h) * integrate(f_fn, 0, 0.5 * h, 200);

    for (int i = 1; i < n; i++) {
        g.a[i] = Kh[i - 1] / (h * h);
        double xl = g.x[i] - 0.5 * h;
        double xr = g.x[i] + 0.5 * h;
        g.d[i] = integrate(q_fn, xl, xr, 200) / h;
        g.phi[i] = integrate(f_fn, xl, xr, 200) / h;
    }

    g.a[n] = Kh[n - 1] / (h * h);
    g.d[n] = 1 / (0.5 * h) * integrate(q_fn, 1.0 - 0.5 * h, 1.0, 200);
    g.phi[n] = 1 / (0.5 * h) * integrate(f_fn, 1.0 - 0.5 * h, 1.0, 200);

    return g;
}

// ─────────────────────────────────────────────────────────────
// Метод прогонки (Thomas algorithm)
// Система: -a_i*v_{i-1} + D_i*v_i - c_i*v_{i+1} = phi_i
//   D_i = a_i+c_i+d_i
// Граничные условия: v[0]=mu1, v[n]=mu2
// ─────────────────────────────────────────────────────────────

static std::vector<double> thomas(const Grid& g, double mu1, double mu2, bool mixed)
{
    int n = g.n;
    double h = 1.0 / n;
    std::vector<double> v(n + 1, 0);

    // Граничные уравнения смешанной задачи выводятся балансом на полуячейках
    // [0, h/2] и [1-h/2, 1] (см. вывод в шапке файла). Для тестовой задачи
    // d[0]=Q1S, phi[0]=F1S и т.д. вычисляются точно — отдельной "isTest"
    // ветки не требуется, и она бы давала только первый порядок.
    std::vector<double> al(n + 1, 0), be(n + 1, 0);
    if (mixed) {
        double denomL = GAMMA1 + 0.5 * h * g.d[0] + g.a[1] * h;
        al[1] = (g.a[1] * h) / denomL;
        be[1] = (GAMMA1 * THETA1 + 0.5 * h * g.phi[0]) / denomL;
    }
    else {
        al[1] = 0; be[1] = mu1;
    }

    for (int i = 1; i <= n - 1; i++) {
        double D = g.a[i] + g.a[i + 1] + g.d[i] - g.a[i] * al[i];
        al[i + 1] = g.a[i + 1] / D;
        be[i + 1] = (g.phi[i] + g.a[i] * be[i]) / D;
    }

    if (mixed) {
        double koh = g.a[n] * h;
        v[n] = (GAMMA2 * THETA2 + 0.5 * h * g.phi[n] + koh * be[n])
             / (GAMMA2 + 0.5 * h * g.d[n] + koh * (1.0 - al[n]));
    }
    else {
        v[n] = mu2;
    }
    for (int i = n - 1; i >= 0; i--) v[i] = al[i + 1] * v[i+1] + be[i+1];

    return v;
}

// ─────────────────────────────────────────────────────────────
// Результаты решения
// ─────────────────────────────────────────────────────────────

struct SolveResult {
    int n;
    std::vector<double> x, v, v2, u;
    double eps1, eps2;    // eps1: max|u-v|  (test);  eps2: max|v-v2| (main)
    double maxX;
    int    maxIdx;
};

static SolveResult solveTest(int n, bool mixed)
{
    Grid g = buildGrid(n, kTest, qTest, fTest);
    auto v = thomas(g, MU1, MU2, mixed);

    SolveResult res;
    res.n = n; res.x = g.x; res.v = v; res.eps1 = 0; res.maxIdx = 0;
    res.u.resize(n + 1);
    for (int i = 0; i <= n; i++) {
        res.u[i] = uAnalytic(g.x[i], mixed);
        double e = std::abs(res.u[i] - v[i]);
        if (e > res.eps1) { res.eps1 = e; res.maxIdx = i; }
    }
    res.maxX = g.x[res.maxIdx];
    return res;
}

static SolveResult solveMain(int n, bool mixed)
{
    Grid g = buildGrid(n, kMain, qMain, fMain);
    Grid g2 = buildGrid(2 * n, kMain, qMain, fMain);
    auto v = thomas(g, MU1, MU2, mixed);
    auto v2 = thomas(g2, MU1, MU2, mixed);

    SolveResult res;
    res.n = n; res.x = g.x; res.v = v; res.eps2 = 0; res.maxIdx = 0;
    res.v2.resize(n + 1);
    for (int i = 0; i <= n; i++) {
        res.v2[i] = v2[2 * i];
        double e = std::abs(v[i] - v2[2 * i]);
        if (e > res.eps2) { res.eps2 = e; res.maxIdx = i; }
    }
    res.maxX = g.x[res.maxIdx];
    return res;
}