#include "labs.hpp"

int main()
{
    srand(time(NULL));
    std::string filename_in, filename_out;
    FILE *f_in, *f_out;
    unsigned char mode;
    u_int8_t buff8, mas[3];
    long long N, d, c, encrypt;

    std::cout << "e - keyboard input\ng - parameter generation\n";
    std::cin >> mode;
    if(mode == 'g')
    {
        if(!generate_RSA_parameters(&N, &d, &c, 256, 2000))     //256 - N > m, 2000 - ограничение сверху 4000000 для N
            return 0;
        std::cout << "N = " << N << "\n";
        std::cout << "d = " << d << "\n";
        std::cout << "c = " << c << "\n";

    }
    else if(mode == 'e')
    {
        std::cout << "N = ";
        std::cin >> N;
        std::cout << "d = ";
        std::cin >> d;
        std::cout << "c = ";
        std::cin >> c;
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
            encrypt = RSA_alg(N, d, c, buff8, true);
            //заполнение массива из 3 байтов
            int shift = 16;
            for(int i = 0; i < 3; ++i)
            {
                mas[i] = (encrypt >> shift) & 0xFF;
                shift -= 8;
            }
            fwrite(&mas, sizeof(u_int8_t), 3, f_out);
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

        while(fread(&mas, sizeof(u_int8_t), 3, f_in) == 3)
        {
            encrypt = 0;
            for(int i = 0; i < 3; ++i)
            {
                encrypt += mas[i];
                if(i != 2)
                    encrypt <<= 8;
            }
            buff8 = RSA_alg(N, d, c, encrypt, false);
            fwrite(&buff8, sizeof(u_int8_t), 1, f_out);
        }
        fclose(f_in);
        fclose(f_out);
    }
    
    return 0;
}