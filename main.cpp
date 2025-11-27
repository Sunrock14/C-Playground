#include <iostream>
#include "fmt_usage.h"
#include "cpr_usage.h"
#include "boost_usage.h"
#include "operators.h"

namespace mainView {
	void fmt_func_view() {
		//fmtusage:: bunlar fonksiyonun nereden geldiðini anlatýyor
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

	void operators_view() {
		operators::operators_example();
	}
}

int main() {
	std::cout << "Hello, World!" << std::endl;

	//mainView::fmt_func_view();
	//mainView::cpr_func_view();
	mainView::boost_func_view();

	return 0;
}

