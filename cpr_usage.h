#pragma once
#include <string>
#include <iostream>
#include <cpr/cpr.h>

namespace _api_request_helper
{
	std::string GetWeatherByLatitudeAndLongitude(std::string& latitude, std::string& longitude);
	std::string PostAnythingToApi(std::string& url, std::string& data);
}