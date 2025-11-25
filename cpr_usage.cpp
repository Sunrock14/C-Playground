#include "cpr_usage.h"

namespace _api_request_helper
{
	std::string _api_request_helper::GetWeatherByLatitudeAndLongitude(std::string& latitude, std::string& longitude)
	{
		std::string url =
			"https://api.open-meteo.com/v1/forecast?latitude=" + latitude +
			"&longitude= " + longitude + "&hourly=temperature_2m";

		cpr::Response r = cpr::Get(
			cpr::Url{ url }
		);

		if (r.status_code != 200) // 200 deðilse hata dön
		{
			return "API ERROR: " + std::to_string(r.status_code);
		}

		// Bu parse etmeyi öðren!
		return r.text;
	}

	std::string _api_request_helper::PostAnythingToApi(std::string& url, std::string& data)
	{
		cpr::Response r = cpr::Post(
			cpr::Url{ url },
			cpr::Body{ data },
			cpr::Header{ {"Content-Type", "application/json"} }
		);
		if (r.status_code != 200) // 200 deðilse hata dön
		{
			return "API ERROR: " + std::to_string(r.status_code);
		}
		return r.text;
	}
}