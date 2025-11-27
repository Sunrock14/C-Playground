#include "boost_usage.h"
#include <boost/lexical_cast.hpp>
#include <boost/format.hpp>

void BoostExamples::lexicalCastExample() {
    std::cout << "\n=== 1. BOOST LEXICAL CAST ===\n";

    try {
        // String'den sayýya
        int number = boost::lexical_cast<int>("12345");
        std::cout << "String '12345' -> int: " << number << std::endl;

        // Sayýdan string'e
        std::string str = boost::lexical_cast<std::string>(3.14159);
        std::cout << "double 3.14159 -> string: " << str << std::endl;

        // Float'tan int'e
        int rounded = boost::lexical_cast<int>(42.7f);
        std::cout << "float 42.7 -> int: " << rounded << std::endl;

        // Hatalý dönüþüm
        try {
            int invalid = boost::lexical_cast<int>("abc");
        }
        catch (const boost::bad_lexical_cast& e) {
            std::cout << "Hata yakalandý: " << e.what() << std::endl;
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Hata: " << e.what() << std::endl;
    }
}
// AI'in verdiði örnek
void BoostExamples::formatExample() {
    std::cout << "\n=== 2. BOOST FORMAT ===\n";

    std::string name = "Ahmet";
    int age = 25;
    double salary = 5000.50;

    // Format kullanýmý
    std::string formatted = boost::str(
        boost::format("Ýsim: %1%, Yaþ: %2%, Maaþ: %3$.2f TL") % name % age % salary
    );
    std::cout << formatted << std::endl;

    // Farklý format örneði
    std::cout << boost::format("Onluk: %d, Onaltýlýk: %x, Bilimsel: %e\n")
        % 255 % 255 % 255.0;
}