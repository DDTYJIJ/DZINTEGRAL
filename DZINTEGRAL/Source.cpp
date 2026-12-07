#include <iostream>
#include <Windows.h>
#include <cmath>

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    double a = 0.0;
    double b = 1.0;
    double SniperIntegrl = std::exp(1.0) - std::exp(0.0);

    double MidUgal = 0.0;
    double Trapecia = 0.0;
    double GomerSimpson = 0.0;

    std::cout.setf(std::ios::fixed);
    std::cout.precision(8);

    std::cout << "Точное значение: " << SniperIntegrl << "\n\n";

    for (int n = 4; n <= 64; n *= 2)
    {
        double h = (b - a) / n;

        double SumMid = 0.0;
        for (int i = 0; i < n; i++)
        {
            double x = a + h * (i + 0.5);
            SumMid += std::exp(x);
        }
        double IntegralMid = SumMid * h;
        double POGRESHTNOSTMID = std::fabs(SniperIntegrl - IntegralMid);

        double SumTrap = (std::exp(a) + std::exp(b)) / 2.0;
        for (int i = 1; i < n; i++)
        {
            double x = a + h * i;
            SumTrap += std::exp(x);
        }
        double IntegralTrapecia = SumTrap * h;
        double POGRESHTNOSTTrapecia = std::fabs(SniperIntegrl - IntegralTrapecia);

        double SumGomerSimpson = std::exp(a) + std::exp(b);
        for (int i = 1; i < n; i++)
        {
            double x = a + h * i;
            if (i % 2 == 0)
            {
                SumGomerSimpson += 2.0 * std::exp(x);
            }
            else
            {
                SumGomerSimpson += 4.0 * std::exp(x);
            }
        }
        double IntegralGomerSimpson = SumGomerSimpson * (h / 3.0);
        double POGRESHTNOSTGomerSimpson = std::fabs(SniperIntegrl - IntegralGomerSimpson);

        std::cout << "n = " << n << ":\n";

        std::cout << "Средние прямоугольники: (Integral) = " << IntegralMid << ", (Error) = " << POGRESHTNOSTMID;
        if (n > 4)
        {
            std::cout << ", (MiniPograshnosti) = " << (MidUgal / POGRESHTNOSTMID);
        }
        std::cout << "\n";

        std::cout << "Трапеции: (Integral) = " << IntegralTrapecia << ", (Error) = " << POGRESHTNOSTTrapecia;
        if (n > 4)
        {
            std::cout << ", (MiniPograshnosti) = " << (Trapecia / POGRESHTNOSTTrapecia);
        }
        std::cout << "\n";

        std::cout << "Симпсон: (Integral) = " << IntegralGomerSimpson << ", (Error) = " << POGRESHTNOSTGomerSimpson;
        if (n > 4)
        {
            std::cout << ", (MiniPograshnosti) = " << (GomerSimpson / POGRESHTNOSTGomerSimpson);
        }
        std::cout << "\n\n";

        MidUgal = POGRESHTNOSTMID;
        Trapecia = POGRESHTNOSTTrapecia;
        GomerSimpson = POGRESHTNOSTGomerSimpson;
    }

    return 0;
}
