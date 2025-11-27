#include "fmt_usage.h"
#include "cpr_usage.h"
#include "boost_usage.h"
#include "openssl_usage.h"
#include "icu_usage.h"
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
		operator_usage::operators_example();
	}

	void openssl_func_view() {
		openssl_usage::run_all_examples();
	}

	void icu_func_view() {
		icu_usage::run_all_examples();
	}
}


int main() {

	mainView::icu_func_view();

	return 0;
}



