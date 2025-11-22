#include "labs.hpp"

int main()
{
    srand(time(NULL));
    std::string filename_in, filename_out;
    FILE *f_in, *f_out;
    unsigned char mode;
    u_int8_t buff8;
    u_int16_t buff16;
    long long p, C_a, C_b, D_a, D_b;
    
    std::cout << "e - keyboard input\ng - parameter generation\n";
    std::cin >> mode;
    if(mode == 'g')
    {
        if(!generate_Shamir_parameters(&p, &C_a, &C_b))
            return 0;
        std::cout << "p = " << p << "\n";
        std::cout << "Ca = " << C_a << "\n";
        std::cout << "Cb = " << C_b << "\n";
        
    }
    else if(mode == 'e')
    {
        std::cout << "p = ";
        std::cin >> p;
        std::cout << "Ca = ";
        std::cin >> C_a;
        std::cout << "Cb = ";
        std::cin >> C_b;
        if(!check_Shamir_parameters(p, C_a, C_b))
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
            buff16 = Shamir(p, C_a, C_b, D_a, D_b, buff8, true);
            buff8 = (buff16 & 0xFF00) >> 8;
            fwrite(&buff8, sizeof(u_int8_t), 1, f_out);
            buff8 = (buff16 & 0xFF);
            fwrite(&buff8, sizeof(u_int8_t), 1, f_out);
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

        if(!generate_Shamir_D(p, C_a, C_b, &D_a, &D_b))
            return 0;
        
        while(fread(&buff8, sizeof(u_int8_t), 1, f_in) == 1)
        {
            buff16 = buff8 << 8;
            fread(&buff8, sizeof(u_int8_t), 1, f_in);
            buff16 += buff8;
            buff8 = Shamir(p, C_a, C_b, D_a, D_b, buff16, false);
            fwrite(&buff8, sizeof(u_int8_t), 1, f_out);
        }
        fclose(f_in);
        fclose(f_out);
    }
    return 0;
}