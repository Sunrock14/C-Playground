#include "fmt_usage.h"

namespace fmtusage
{
	void color()
	{
		fmt::print(
			fg(fmt::color::crimson) | 
			fmt::emphasis::bold, "hapishane turuncusu!\n");

		fmt::print(
			fg(fmt::color::forest_green) | 
			fmt::emphasis::italic, "italic yesil\n");

		fmt::print(
			fg(fmt::color::dark_orchid) | 
			fmt::emphasis::bold, "Kalın mor! kalin olmamis ama olsun\n");
	}
	void numbered_formatting()
	{
		fmt::print("Pi ≈ {:.2f}\n", 3.14159);
	}
}