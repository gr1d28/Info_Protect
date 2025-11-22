#include "labs.hpp"

int main()
{
    srand(time(NULL));
    u_int64_t m, k, p, g, xa, xb;
    u_int8_t buff8_in[8], buff8_out[8];
    std::size_t read_count = 0;
    std::string filename_in, filename_out;
    FILE *f_in, *f_out;
    unsigned char mode;

    std::cout << "e - keyboard input\ng - parameter generation\n";
    std::cin >> mode;
    if(mode == 'g')
    {
        if(!generate_Vernam_parameters(&p, &g, &xa, &xb))
            return 0;
        k = Hellman(p, g, xa, xb);
        if(k == __UINT64_MAX__)
            return 0;
        std::cout << "k = " << k << "\n";
    }
    else if(mode == 'e')
    {
        std::cout << "k = ";
        std::cin >> k;
    }
    else
        return 0;

    std::cout << "Enter input filename: ";
    std::cin >> filename_in;
    std::cout << "Enter output filename: ";
    std::cin >> filename_out;

    f_in = fopen(filename_in.c_str(), "rb");
    f_out = fopen(filename_out.c_str(), "wb");

    while((read_count = fread(&buff8_in, sizeof(u_int8_t), 8, f_in)) == 8)
    {
        m = 0;
        for(std::size_t i = 0; i < read_count; ++i)
        {
            m += buff8_in[i];
            if(i != read_count - 1)
                m <<= 8;
        }
        m = Vernam(k, m);
        for(std::size_t i = read_count; i > 0; --i)
        {
            buff8_out[i - 1] = m & 0xFF;
            m >>= 8;
        }
        fwrite(&buff8_out, sizeof(u_int8_t), 8, f_out);
    }
    if(read_count > 0)
    {
        u_int64_t k_temp = k % static_cast<u_int64_t>(std::pow(256, read_count));
        m = 0;
        for(std::size_t i = 0; i < read_count; ++i)
        {
            m += buff8_in[i];
            if(i != read_count - 1)
                m <<= 8;
        }
        m = Vernam(k_temp, m);
        for(std::size_t i = read_count; i > 0; --i)
        {
            buff8_out[i - 1] = m & 0xFF;
            m >>= 8;
        }
        fwrite(&buff8_out, sizeof(u_int8_t), read_count, f_out);
    }
    fclose(f_in);
    fclose(f_out);
    return 0;
}