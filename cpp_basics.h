#pragma once
#include <iostream>
#include <string>
#include <typeinfo>
#include <vector>

namespace cpp_basics
{
	class BasicExamples {
	public:
		/// <summary>
		/// Deðiþken tanýmlama ve kullanma örnekleri
		/// </summary>
		void variables_example();
		/// <summary>
		/// Dizi tanýmlama 
		/// </summary>
		void arrays_example();
		/// <summary>
		/// Operatör kullanýmý
		/// </summary>
		void operators_example();
		/// <summary>
		///if-else, switch ve Ternary örnekleri
		/// </summary>
		void conditionals_example();
		/// <summary>
		/// Döngü örnekleri
		/// </summary>
		void loops_example();
	};	
	class PointerExamples {
	public:
		/// <summary>
		/// Referans
		/// </summary>
		void references_example();
		/// <summary>
		/// Pointer kullanýmý
		/// </summary>
		void pointers_example();
	};

	class AdvancedExamples {
	public:
		/// <summary>
		/// 
		/// </summary>
		void functions_example(int x, std::string y, bool z);
		void io_example();
		void regex_example();
		void stl_example();
		void smart_pointers_example();
		void thread_example();
		void random_number_example();
	};
}
