#include "labs.hpp"

int main()
{
    long long fp = fast_pow(658, 36, 5474), a, b;
    std::cout << "fp = " << fp << "\n";
    if(ferma(97, 100))
    {
        std::cout << "97 probably prime\n";
    }
    else
    {
        std::cout << "97 composite\n";
    }
    if(ferma(91, 100))
    {
        std::cout << "91 probably prime\n";
    }
    else
    {
        std::cout << "91 composite\n";
    }

    std::cout << "ax + by = gcd(a, b)\n";
    std::cout << "a = ";
    std::cin >> a;
    std::cout << "b = ";
    std::cin >> b;
    std::cout << "gcd(" << a << ", " << b << ") = " << gcd(a, b) << "\n";

    return 0;
}