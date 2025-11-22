#include "labs.hpp"

int main()
{
    srand(time(NULL));
    std::string filename_doc, filename_signature;
    FILE *doc, *signature;
    unsigned char mode;
    uint16_t q, x;
    long long p, g;

    std::cout << "e - keyboard input\ng - parameter generation\n";
    std::cin >> mode;
    if(mode == 'g')
    {
        generate_FIPS_parameters(&q, &x, &g, &p);
        std::cout << "p = " << p << "\n";
        std::cout << "q = " << q << "\n";
        std::cout << "g = " << g << "\n";
        std::cout << "x = " << x << "\n";
    }
    else if(mode == 'e')
    {
        std::cout << "p = ";
        std::cin >> p;
        std::cout << "q = ";
        std::cin >> q;
        std::cout << "g = ";
        std::cin >> g;
        std::cout << "x = ";
        std::cin >> x;
        if(!check_FIPS_parameters(q, x, g, p))
            return 0;
    }
    else
        return 0;
    
    std::cout << "e - subscribe\nc - check subscribe\n";
    std::cin >> mode;
    if(mode == 'e')
    {
        std::cout << "Enter document filename: ";
        std::cin >> filename_doc;
        std::cout << "Enter signature filename: ";
        std::cin >> filename_signature;

        doc = fopen(filename_doc.c_str(), "rb");
        signature = fopen(filename_signature.c_str(), "wb");

        if(!FIPS_signature(doc, signature, q, x, g, p, true))
            std::cerr << "The file was not signed\n";

        fclose(doc);
        fclose(signature);
    }
    else if(mode == 'c')
    {
        std::cout << "Enter document filename: ";
        std::cin >> filename_doc;
        std::cout << "Enter signature filename: ";
        std::cin >> filename_signature;

        doc = fopen(filename_doc.c_str(), "rb");
        signature = fopen(filename_signature.c_str(), "rb");

        if(FIPS_signature(doc, signature, q, x, g, p, false))
            std::cout << "The signature is correct\n";

        fclose(doc);
        fclose(signature);
    }

    return 0;
}