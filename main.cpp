#include <iostream>
#include "fmt_usage.h"
#include "cpr_usage.h"

int main() {
	std::cout << "Hello, World!" << std::endl;
	fmtusage::color();
	fmtusage::numbered_formatting();

	std::string lat = "41,0138";
	std::string lng = "28,9497";
	std::string result = _api_request_helper::GetWeatherByLatitudeAndLongitude(lat,lng);

	std::cout << result << std::endl;
	return 0;
}