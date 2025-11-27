#include "operators.h"
#include <fmt/core.h>
#include <iostream>

namespace operator_usage 
{
	void operators_example() 
	{
		int a = 5;
		int b = 10;

		//basic
		std::cout << "a + b = " << (a + b) << std::endl;
		std::cout << "b - a = " << b - a << std::endl;
		std::cout << "a * b = " << a * b << std::endl;
		std::cout << "a / b = " << a / b << std::endl;
		std::cout << "a % b = " << a % b << std::endl;

		//eþitlik
		std::cout << "a == b: " << (a == b) << std::endl;
		std::cout << "a != b: " << (a != b) << std::endl;

		//ve veya
		std::cout << "a && b: " << (a && b) << std::endl;
		std::cout << "a || b: " << (a || b) << std::endl;

		std::cout << "!a: " << !a << std::endl;
	}
}