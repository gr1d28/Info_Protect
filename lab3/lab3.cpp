#include <iostream>
#include <cmath>
#include <time.h>

long long myrand(long long min, long long max)
{
    return (min + rand()%(max-min+1));
}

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

long long Hellman(long long p, long long g, long long X_a, long long X_b)
{
    while(!ferma(p, 100))
    {
        std::cout << "The number P = " << p << ", is not prime\n";
        std::cout << "Enter new P = ";
        std::cin >> p;
    }
    
}

int main()
{

}