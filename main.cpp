#include "fmt_usage.h"
#include "cpr_usage.h"
#include "boost_usage.h"

namespace mainView {
	void fmt_func_view() {
		fmtusage::color();
		fmtusage::numbered_formatting();
	}

	void cpr_func_view() {
		std::string lat = "41,0138";
		std::string lng = "28,9497";
		std::string result = _api_request_helper::GetWeatherByLatitudeAndLongitude(lat, lng);
		std::cout << result << std::endl;
	}

	void boost_func_view() {
		BoostExamples::lexicalCastExample();
		BoostExamples::formatExample();

	}
}


int main() {

	mainView::boost_func_view();

	return 0;
}



