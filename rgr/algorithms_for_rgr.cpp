#include <time.h>
#include <stdlib.h>
#include <iostream>

__int128_t fast_pow(__int128_t a, __int128_t x, __int128_t p)
{
    __int128_t y = 1;
    while(x > 0)
    {
        if(x & 1)
            y = (y * a) % p;
        a = (a * a) % p;
        x >>= 1;
    }
    return y;
}

long long myrand(long long min, long long max)
{
    return (min + rand()%(max-min+1));
}

//вероятность, что число n простое (1/(2^k)%)
bool ferma(long long n, int k)
{
    long long a;
    for(int i = 0; i < k; ++i)
    {
        a = myrand(1, n - 1);
        if(fast_pow(a, n - 1, n) != 1)
        {
            return false;
        }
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

//поиск наибольшего общего делителя
long long gcd(long long a, long long b)
{
    long long U[3] = {0, 1, 0}, V[3] = {0, 0, 1}, T[3], q;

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
     /*std::cout << "gcd(" << a << ", " << b << ") = " << U[0] << "\nx = "\
      << U[1] << ", y = " << U[2] << "\n";*/
    return U[0];
}

long long inversion(long long m, long long c)
{
    if(gcd(c, m) != 1)
    {
        std::cerr << "m == " << m << " is not coprime with c == " << c << "\n";
        return -1;
    }

    long long U[2] = {0, 0}, V[2] = {0, 1}, T[2], q, d;

    U[0] = m;
    V[0] = c;

    while(V[0])
    {
        q = U[0] / V[0];
        T[0] = U[0] % V[0];
        T[1] = U[1] - q * V[1];

        for(int i = 0; i < 2; ++i)
        {
            U[i] = V[i];
            V[i] = T[i];
        }
    }

    d = U[1] + m;

    //проверка
    // if((c * d % m) != 1)
    // {
    //     std::cerr << "Error in the inversion() function\n";
    //     return -1;
    // }

    return d;
}

bool generate_RSA_parameters(long long *N, long long *d, long long *c, int min, int max)
{
    long long P, Q, fi, gcd_res;
    bool gen_P, gen_Q;
    gen_P = gen_Q= false;
    // int min = 256; //для char

    P = myrand(min, max);
    for(int i = 0; i < 1000; ++i)
    {
        if(ferma(P, 100))
        {
            gen_P = true;
            break;
        }
        P = myrand(min, max);
    }
    if(!gen_P)
    {
        std::cerr << "Error when generating P\n";
        return false;
    }

    Q = myrand(min, max);
    for(int i = 0; i < 1000; ++i)
    {
        if(ferma(Q, 100))
        {
            if(P != Q)
            {
                gen_Q = true;
                break;
            }
        }
        Q = myrand(min, max);
    }
    if(!gen_Q)
    {
        std::cerr << "Error when generating Q\n";
        return false;
    }

    *N = P * Q;
    fi = (P - 1) * (Q - 1);

    for(int i = 0; i < 1000; i++)
    {
        *d = myrand(2, fi - 1);     //d < fi по условию
        gcd_res = gcd(*d, fi);
        if(gcd_res == 1)
            break;
    }
    if(gcd_res != 1)
    {
        std::cerr << "Error when generating d\n";
        return false;
    }

    *c = inversion(fi, *d);
    if(*c == -1)
        return false;
    return true;
}
