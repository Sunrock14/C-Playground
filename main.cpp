#include "fmt_usage.h"
#include "cpr_usage.h"
#include "boost_usage.h"
#include "openssl_usage.h"
#include "icu_usage.h"
#include "freeimage_usage.h"
#include "cpp_basics.h"

namespace mainView {
	cpp_basics::BasicExamples basic;	

	void variables_view()
	{
		basic.variables_example();
	}
	void operators_view() {
		basic.operators_example();
	}
	void conditionals_view() {
		basic.conditionals_example();
	}
	void arrays_view() {
		basic.arrays_example();
	}
}

namespace externalLibsView {
	void fmt_func_view() {
		//fmtusage:: bunlar fonksiyonun nereden geldi�ini anlat�yor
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
	void openssl_func_view() {
		openssl_usage::run_all_examples();
	}
	void icu_func_view() {
		icu_usage::run_all_examples();
	}
	void freeimage_func_view() {
		using namespace freeimage_usage;

		// FreeImage'ı başlat
		FreeImageHelper::initialize();

		std::cout << "\n========================================" << std::endl;
		std::cout << "FREEIMAGE TEMEL KULLANIM ÖRNEKLERİ" << std::endl;
		std::cout << "========================================\n" << std::endl;

		// Örnek görüntü yolları (kendi görüntülerinizin yollarını kullanın)
		const char* input_image = "image.jpeg";
		const char* output_image = "output.jpg";

		// 1. Görüntü bilgilerini göster
		std::cout << "\n--- 1. Görüntü Bilgileri ---" << std::endl;
		freeimage_usage_basic::print_image_info(input_image);

		// 2. Görüntü yükleme ve kaydetme
		std::cout << "\n--- 2. Görüntü Yükleme ve Kaydetme ---" << std::endl;
		freeimage_usage_basic::load_and_save_image(input_image, "output_copy.jpg");

		// 3. Format dönüştürme (JPEG -> PNG)
		std::cout << "\n--- 3. Format Dönüştürme (JPEG -> PNG) ---" << std::endl;
		freeimage_usage_basic::convert_image_format(input_image, "output.png", FIF_PNG);

		// 4. Görüntü boyutlandırma
		std::cout << "\n--- 4. Görüntü Boyutlandırma ---" << std::endl;
		freeimage_usage_basic::resize_image(input_image, "output_resized.jpg", 800, 600);

		// 5. Görüntü döndürme
		std::cout << "\n--- 5. Görüntü Döndürme (45 derece) ---" << std::endl;
		freeimage_usage_basic::rotate_image(input_image, "output_rotated.jpg", 45.0);

		// 6. Görüntü kırpma
		std::cout << "\n--- 6. Görüntü Kırpma ---" << std::endl;
		freeimage_usage_basic::crop_image(input_image, "output_cropped.jpg", 100, 100, 500, 500);

		std::cout << "\n========================================" << std::endl;
		std::cout << "FREEIMAGE GELİŞMİŞ KULLANIM ÖRNEKLERİ" << std::endl;
		std::cout << "========================================\n" << std::endl;

		// 7. Parlaklık ve kontrast ayarlama
		std::cout << "\n--- 7. Parlaklık ve Kontrast Ayarlama ---" << std::endl;
		freeimage_example_complex::adjust_brightness_contrast(input_image, "output_brightness.jpg", 20.0, 30.0);

		// 8. Gri tonlamaya dönüştürme
		std::cout << "\n--- 8. Gri Tonlamaya Dönüştürme ---" << std::endl;
		freeimage_example_complex::convert_to_grayscale(input_image, "output_grayscale.jpg");

		// 9. Renk derinliği dönüştürme
		std::cout << "\n--- 9. Renk Derinliği Dönüştürme (8-bit) ---" << std::endl;
		freeimage_example_complex::convert_color_depth(input_image, "output_8bit.jpg", 8);

		// 10. Bulanıklaştırma efekti
		std::cout << "\n--- 10. Bulanıklaştırma Efekti ---" << std::endl;
		freeimage_example_complex::apply_blur(input_image, "output_blur.jpg");

		// 11. Keskinleştirme efekti
		std::cout << "\n--- 11. Keskinleştirme Efekti ---" << std::endl;
		freeimage_example_complex::apply_sharpen(input_image, "output_sharpen.jpg");

		// 12. Renk tersine çevirme (negatif)
		std::cout << "\n--- 12. Renk Tersine Çevirme (Negatif) ---" << std::endl;
		freeimage_example_complex::invert_colors(input_image, "output_inverted.jpg");

		// 13. Threshold uygulama
		std::cout << "\n--- 13. Threshold Uygulama ---" << std::endl;
		freeimage_example_complex::apply_threshold(input_image, "output_threshold.jpg", 128);

		// 14. Thumbnail oluşturma
		std::cout << "\n--- 14. Thumbnail Oluşturma ---" << std::endl;
		freeimage_example_complex::create_thumbnail(input_image, "output_thumbnail.jpg", 200);

		// 15. Yatay çevirme
		std::cout << "\n--- 15. Yatay Çevirme ---" << std::endl;
		freeimage_example_complex::flip_image(input_image, "output_flip_h.jpg", true);

		// 16. Dikey çevirme
		std::cout << "\n--- 16. Dikey Çevirme ---" << std::endl;
		freeimage_example_complex::flip_image(input_image, "output_flip_v.jpg", false);

		// 17. Histogram hesaplama
		std::cout << "\n--- 17. Histogram Hesaplama ---" << std::endl;
		freeimage_example_complex::calculate_histogram(input_image);

		// 18. Alfa kanalı ekleme
		std::cout << "\n--- 18. Alfa Kanalı Ekleme ---" << std::endl;
		freeimage_example_complex::add_alpha_channel(input_image, "output_alpha.png");

		// 19. İki görüntüyü birleştirme
		std::cout << "\n--- 19. Görüntüleri Birleştirme ---" << std::endl;
		freeimage_example_complex::composite_images("foreground.png", "background.png", "output_composite.png");

		std::cout << "\n========================================" << std::endl;
		std::cout << "TÜM İŞLEMLER TAMAMLANDI!" << std::endl;
		std::cout << "========================================\n" << std::endl;

		// FreeImage'ı sonlandır
		FreeImageHelper::deinitialize();
	}
}

int main() {

	mainView::variables_view();
	return 0;
}



