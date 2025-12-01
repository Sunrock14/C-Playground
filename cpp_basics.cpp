#include "cpp_basics.h"

namespace cpp_basics
{
	class VariableExamples
	{
	public:

		const double PI = 3.141592653589793;
		constexpr static int MAX_SIZE = 100;

		enum class Color
		{
			Red,
			Green,
			Blue
		};

		struct Point {
			int x;
			int y;
		};

		union Data {
			int i;
			float f;
			char c;
		};

		void staticCounter() {
			static int count = 0;
			count++;
			std::cout << "static count: " << count << std::endl;
		}

		void variables_example()
		{
			int a = 5;
			float b = 3.14f;
			char c = 'A';
			std::string d = "Hello, World!";
			bool flag = true;

			std::cout << "Integer: " << a << std::endl;
			std::cout << "Float: " << b << std::endl;
			std::cout << "Character: " << c << std::endl;
			std::cout << "String: " << d << std::endl;
			std::cout << "Boolean: " << flag << std::endl;
			std::cout << "Size of Integer: " << sizeof(a) << " bytes" << std::endl;
			std::cout << "Size of Float: " << sizeof(b) << " bytes" << std::endl;
			std::cout << "Size of Character: " << sizeof(c) << " bytes" << std::endl;
			std::cout << "Size of String: " << sizeof(d) << " bytes" << std::endl;

			std::cout << "PI sabiti: " << PI << std::endl;
			std::cout << "MAX_SIZE constexpr: " << MAX_SIZE << std::endl;

			Color renk = Color::Green;
			if (renk == Color::Green) {
				std::cout << "Renk: Yesil" << std::endl;
			}

			Point p1 = { 3, 4 };
			std::cout << "Point: (" << p1.x << ", " << p1.y << ")" << std::endl;

			Data data;
			data.i = 10;
			std::cout << "Union int: " << data.i << std::endl;
			data.f = 2.71f;
			std::cout << "Union float: " << data.f << std::endl;
			data.c = 'Z';
			std::cout << "Union char: " << data.c << std::endl;

			staticCounter();
			staticCounter();

			auto x = 42;
			auto y = 3.14;
			auto z = 'c';
			std::cout << "auto x: " << x << " (" << typeid(x).name() << ")" << std::endl;
			std::cout << "auto y: " << y << " (" << typeid(y).name() << ")" << std::endl;
			std::cout << "auto z: " << z << " (" << typeid(z).name() << ")" << std::endl;

			int scopeVar = 1;
			{
				int scopeVar = 2;
				std::cout << "Ýç scopeVar: " << scopeVar << std::endl;
			}
			std::cout << "Dýþ scopeVar: " << scopeVar << std::endl;

			int refA = 10;
			int& refB = refA;
			refB = 20;
			std::cout << "Referans ile deðiþen refA: " << refA << std::endl;

			const int& cref = refA;
			std::cout << "Const referans: " << cref << std::endl;

			int* ptr = nullptr;
			if (ptr == nullptr) {
				std::cout << "ptr þu anda null." << std::endl;
			}
		}
	};

	class ArrayExamples
	{
	public:
		void arrays_example()
		{
			int arr[5] = { 1, 2, 3, 4, 5 };
			for (int i = 0; i < 5; ++i)
			{
				std::cout << "index " << i << ": " << arr[i] << std::endl;
			}

			int sum = 0;
			for (int i = 0; i < 5; ++i)
			{
				sum += arr[i];
			}
			std::cout << "Sum of elements: " << sum << std::endl;
		}
	};

	class OperatorExamples
	{
	public:
		void operators_example()
		{
			int a = 5;
			int b = 10;

			std::cout << "a + b = " << (a + b) << std::endl;
			std::cout << "b - a = " << (b - a) << std::endl;
			std::cout << "a * b = " << (a * b) << std::endl;
			std::cout << "a / b = " << (a / b) << std::endl;
			std::cout << "a % b = " << (a % b) << std::endl;

			std::cout << "a == b: " << (a == b) << std::endl;
			std::cout << "a != b: " << (a != b) << std::endl;

			std::cout << "a && b: " << (a && b) << std::endl;
			std::cout << "a || b: " << (a || b) << std::endl;

			std::cout << "!a: " << (!a) << std::endl;
		}
	};

	class ConditionalExamples
	{
	public:
		void showConditionals() {
			using std::cout;
			using std::endl;
			using std::string;

			// Temel if-else kullanýmý
			int x = -5;
			if (x > 0) {
				cout << "x pozitiftir." << endl;
			}
			else if (x < 0) {
				cout << "x negatiftir." << endl;
			}
			else {
				cout << "x sýfýrdýr." << endl;
			}

			// Çoklu koþul örneði
			int grade = 85;
			if (grade >= 90) {
				cout << "Harf notu: AA" << endl;
			}
			else if (grade >= 80) {
				cout << "Harf notu: BA" << endl;
			}
			else if (grade >= 70) {
				cout << "Harf notu: BB" << endl;
			}
			else {
				cout << "Harf notu: CC veya daha düþük" << endl;
			}

			// Ýç içe if örneði
			int a = 10, b = 20;
			if (a > 0) {
				if (b > 0) {
					cout << "a ve b pozitif" << endl;
				}
			}

			// Ternary (koþul) operatörü
			int age = 17;
			string status = (age >= 18) ? "Yetiþkin" : "Çocuk";
			cout << "Durum: " << status << endl;

			// Switch-case kullanýmý
			int y = 2;
			switch (y) {
			case 1:
				cout << "y = 1" << endl;
				break;
			case 2:
				cout << "y = 2" << endl;
				break;
			case 3:
				cout << "y = 3" << endl;
				break;
			default:
				cout << "y bilinmiyor" << endl;
			}

			// Switch-case ile enum kullanýmý (ileri seviye)
			enum class Gun { Pazartesi, Sali, Carsamba };
			Gun bugun = Gun::Sali;
			switch (bugun) {
			case Gun::Pazartesi:
				cout << "Bugün Pazartesi" << endl;
				break;
			case Gun::Sali:
				cout << "Bugün Salý" << endl;
				break;
			case Gun::Carsamba:
				cout << "Bugün Çarþamba" << endl;
				break;
			}
		}
	};
}
