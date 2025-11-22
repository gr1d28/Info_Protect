#include <iostream>
#include <cmath>
#include <time.h>

long long fast_pow(long long a, long long x, long long p)
{
    long long y = (x & 1) ? a : 1;
    x >>= 1;
    while(x)
    {
        a = static_cast<long long>(std::pow(a, 2)) % p;
        if(x & 1)
            y *= a;
        x >>= 1;
    }
    y = y % p;
    return y;
}

long long myrand(long long min, long long max)
{
    return (min + rand()%(max-min+1));
}

bool ferma(long long n, int k)
{
    long long a;
    srand(time(NULL));
    for(int i = 0; i < k; ++i)
    {
        a = myrand(1, n - 1);
        if(fast_pow(a, n - 1, n) != 1)
            return false;
    }
    return true;
}

void template_fun(long long *U, long long *V, long long *T)
{
    for(int i = 0; i < 3; ++i)
    {
        T[i] = U[i];
        U[i] = V[i];
    }
    for(int i = 0; i < 3; ++i)
        V[i] = T[i];
}

void gcd()
{
    long long U[3] = {0, 1, 0}, V[3] = {0, 0, 1}, T[3], q, a, b;

    std::cout << "ax + by = gcd(a, b)\n";
    std::cout << "a = ";
    std::cin >> a;
    std::cout << "b = ";
    std::cin >> b;

    U[0] = a;
    V[0] = b;

    if(U[0] < V[0])
        template_fun(U, V, T);
    
    while(V[0])
    {
        q = U[0] / V[0];
        T[0] = U[0] % V[0];
        T[1] = U[1] - q * V[1];
        T[2] = U[2] - q * V[2];

        for(int i = 0; i < 3; ++i)
        {
            U[i] = V[i];
            V[i] = T[i];
        }
    }
    std::cout << "gcd(" << a << ", " << b << ") = " << U[0] << "\nx = "\
     << U[1] << ", y = " << U[2] << "\n";
}

int main()
{
    long long fp = fast_pow(658, 36, 5474);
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

    gcd();

    return 0;
}