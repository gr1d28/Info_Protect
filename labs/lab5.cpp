#include "labs.hpp"

int main()
{
    srand(time(NULL));
    std::string filename_in, filename_out;
    FILE *f_in, *f_out;
    unsigned char mode;
    u_int8_t buff8, mas[4];
    u_int16_t a, b;
    long long p, g, x;
    
    std::cout << "e - keyboard input\ng - parameter generation\n";
    std::cin >> mode;
    if(mode == 'g')
    {
        if(!generate_Elgamal_parameters(&p, &g, &x, 256, 2000))
            return 0;
        std::cout << "p = " << p << "\n";
        std::cout << "g = " << g << "\n";
        std::cout << "x = " << x << "\n";
        
    }
    else if(mode == 'e')
    {
        std::cout << "p = ";
        std::cin >> p;
        std::cout << "g = ";
        std::cin >> g;
        std::cout << "x = ";
        std::cin >> x;
        if(!check_Elgamal_parameters(p, g, x))
            return 0;
    }
    else
        return 0;
    std::cout << "e - encrypt\nd - decrypt\n";
    std::cin >> mode;
    if(mode == 'e')
    {
        std::cout << "Enter input filename: ";
        std::cin >> filename_in;
        std::cout << "Enter output filename: ";
        std::cin >> filename_out;

        f_in = fopen(filename_in.c_str(), "rb");
        f_out = fopen(filename_out.c_str(), "wb");

        while(fread(&buff8, sizeof(u_int8_t), 1, f_in) == 1)
        {
            Elgamal(p, g, x, &buff8, &a, &b, true);
            //заполнение массива из 4 байтов (a, b)
            mas[0] = (a >> 8);
            mas[1] = a & 0xFF;
            mas[2] = (b >> 8);
            mas[3] = b & 0xFF;
            fwrite(&mas, sizeof(u_int8_t), 4, f_out);
        }
        fclose(f_in);
        fclose(f_out);
    }
    else if(mode == 'd')
    {
        std::cout << "Enter input filename: ";
        std::cin >> filename_in;
        std::cout << "Enter output filename: ";
        std::cin >> filename_out;

        f_in = fopen(filename_in.c_str(), "rb");
        f_out = fopen(filename_out.c_str(), "wb");

        while(fread(&mas, sizeof(u_int8_t), 4, f_in) == 4)
        {
            a = (mas[0] << 8) + mas[1];
            b = (mas[2] << 8) + mas[3];
            Elgamal(p, g, x, &buff8, &a, &b, false);
            fwrite(&buff8, sizeof(u_int8_t), 1, f_out);
        }
        fclose(f_in);
        fclose(f_out);
    }
    return 0;
}