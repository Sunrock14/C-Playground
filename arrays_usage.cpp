#include "arrays_usage.h"

namespace arrays_usage 
{
	void arrays_example() 
	{		
		int arr[5] = { 1, 2, 3, 4, 5 };

		//length fonksiyonun hangi kütüphane  bak
		for (int i = 0; i < 5; ++i) 
		{
			std::cout << "index " << i << ": " << arr[i] << std::endl;
		}

		// Dizinin elemanlarýný toplama
		int sum = 0;
		for (int i = 0; i < 5; ++i) 
		{
			sum += arr[i];
		}
		std::cout << "Sum of elements: " << sum << std::endl;
	}
}