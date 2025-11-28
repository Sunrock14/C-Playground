#include "freeimage_usage.h"

using namespace freeimage_usage;

// =============================================================================
// FreeImageHelper - Yardımcı Fonksiyonlar
// =============================================================================

void FreeImageHelper::initialize()
{
	FreeImage_Initialise();
	std::cout << "FreeImage Version: " << FreeImage_GetVersion() << std::endl;
	std::cout << "FreeImage Copyright: " << FreeImage_GetCopyrightMessage() << std::endl;
}

void FreeImageHelper::deinitialize()
{
	FreeImage_DeInitialise();
}

FREE_IMAGE_FORMAT FreeImageHelper::get_file_type(const char* filename)
{
	FREE_IMAGE_FORMAT fif = FreeImage_GetFileType(filename, 0);
	if (fif == FIF_UNKNOWN) {
		fif = FreeImage_GetFIFFromFilename(filename);
	}
	return fif;
}

const char* FreeImageHelper::get_format_name(FREE_IMAGE_FORMAT format)
{
	return FreeImage_GetFormatFromFIF(format);
}

// =============================================================================
// freeimage_usage_basic - Temel İşlemler
// =============================================================================

bool freeimage_usage_basic::load_and_save_image(const char* input_path, const char* output_path)
{
	// Dosya formatını otomatik tespit et
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);

	if (fif == FIF_UNKNOWN) {
		std::cerr << "Bilinmeyen dosya formatı: " << input_path << std::endl;
		return false;
	}

	// Görüntüyü yükle
	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) {
		std::cerr << "Görüntü yüklenemedi: " << input_path << std::endl;
		return false;
	}

	std::cout << "Görüntü başarıyla yüklendi: " << input_path << std::endl;
	std::cout << "Boyut: " << FreeImage_GetWidth(dib) << "x" << FreeImage_GetHeight(dib) << std::endl;
	std::cout << "BPP: " << FreeImage_GetBPP(dib) << std::endl;

	// Çıktı formatını belirle
	FREE_IMAGE_FORMAT out_fif = FreeImageHelper::get_file_type(output_path);
	if (out_fif == FIF_UNKNOWN) {
		out_fif = fif; // Aynı formatı kullan
	}

	// Görüntüyü kaydet
	bool result = FreeImage_Save(out_fif, dib, output_path);

	FreeImage_Unload(dib);

	if (result) {
		std::cout << "Görüntü başarıyla kaydedildi: " << output_path << std::endl;
	} else {
		std::cerr << "Görüntü kaydedilemedi: " << output_path << std::endl;
	}

	return result;
}

bool freeimage_usage_basic::convert_image_format(const char* input_path, const char* output_path, FREE_IMAGE_FORMAT format)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Görüntü dönüştürülüyor: " << FreeImageHelper::get_format_name(fif)
	          << " -> " << FreeImageHelper::get_format_name(format) << std::endl;

	// Bazı formatlar için özel dönüşümler gerekebilir
	FIBITMAP* converted = nullptr;

	if (format == FIF_JPEG && FreeImage_GetBPP(dib) != 24) {
		// JPEG için 24-bit'e dönüştür
		converted = FreeImage_ConvertTo24Bits(dib);
		FreeImage_Unload(dib);
		dib = converted;
	}

	bool result = FreeImage_Save(format, dib, output_path);
	FreeImage_Unload(dib);

	return result;
}

void freeimage_usage_basic::print_image_info(const char* image_path)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(image_path);
	if (fif == FIF_UNKNOWN) {
		std::cerr << "Bilinmeyen format!" << std::endl;
		return;
	}

	FIBITMAP* dib = FreeImage_Load(fif, image_path);
	if (!dib) {
		std::cerr << "Görüntü yüklenemedi!" << std::endl;
		return;
	}

	std::cout << "\n=== GÖRÜNTÜ BİLGİLERİ ===" << std::endl;
	std::cout << "Dosya: " << image_path << std::endl;
	std::cout << "Format: " << FreeImageHelper::get_format_name(fif) << std::endl;
	std::cout << "Genişlik: " << FreeImage_GetWidth(dib) << " piksel" << std::endl;
	std::cout << "Yükseklik: " << FreeImage_GetHeight(dib) << " piksel" << std::endl;
	std::cout << "Bit Derinliği: " << FreeImage_GetBPP(dib) << " bpp" << std::endl;
	std::cout << "Renk Tipi: " << FreeImage_GetColorType(dib) << std::endl;
	std::cout << "Pitch: " << FreeImage_GetPitch(dib) << " bytes" << std::endl;
	std::cout << "DPI: " << FreeImage_GetDotsPerMeterX(dib) / 39.37 << " x "
	          << FreeImage_GetDotsPerMeterY(dib) / 39.37 << std::endl;
	std::cout << "Transparent: " << (FreeImage_IsTransparent(dib) ? "Evet" : "Hayır") << std::endl;

	FREE_IMAGE_TYPE image_type = FreeImage_GetImageType(dib);
	std::cout << "Image Type: ";
	switch (image_type) {
		case FIT_BITMAP: std::cout << "Standard bitmap"; break;
		case FIT_UINT16: std::cout << "16-bit unsigned int"; break;
		case FIT_INT16: std::cout << "16-bit signed int"; break;
		case FIT_UINT32: std::cout << "32-bit unsigned int"; break;
		case FIT_INT32: std::cout << "32-bit signed int"; break;
		case FIT_FLOAT: std::cout << "32-bit float"; break;
		case FIT_DOUBLE: std::cout << "64-bit double"; break;
		case FIT_COMPLEX: std::cout << "Complex"; break;
		case FIT_RGB16: std::cout << "48-bit RGB"; break;
		case FIT_RGBA16: std::cout << "64-bit RGBA"; break;
		case FIT_RGBF: std::cout << "96-bit RGB float"; break;
		case FIT_RGBAF: std::cout << "128-bit RGBA float"; break;
		default: std::cout << "Unknown"; break;
	}
	std::cout << std::endl;

	FreeImage_Unload(dib);
}

bool freeimage_usage_basic::resize_image(const char* input_path, const char* output_path, int new_width, int new_height)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Görüntü yeniden boyutlandırılıyor: "
	          << FreeImage_GetWidth(dib) << "x" << FreeImage_GetHeight(dib)
	          << " -> " << new_width << "x" << new_height << std::endl;

	// FILTER_CATMULLROM yüksek kaliteli yeniden boyutlandırma sağlar
	FIBITMAP* resized = FreeImage_Rescale(dib, new_width, new_height, FILTER_CATMULLROM);
	FreeImage_Unload(dib);

	if (!resized) return false;

	bool result = FreeImage_Save(fif, resized, output_path);
	FreeImage_Unload(resized);

	return result;
}

bool freeimage_usage_basic::rotate_image(const char* input_path, const char* output_path, double angle)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Görüntü döndürülüyor: " << angle << " derece" << std::endl;

	// Görüntüyü döndür (arka plan beyaz olacak)
	FIBITMAP* rotated = FreeImage_Rotate(dib, angle, nullptr);
	FreeImage_Unload(dib);

	if (!rotated) return false;

	bool result = FreeImage_Save(fif, rotated, output_path);
	FreeImage_Unload(rotated);

	return result;
}

bool freeimage_usage_basic::crop_image(const char* input_path, const char* output_path, int left, int top, int right, int bottom)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Görüntü kırpılıyor: (" << left << "," << top << ") - (" << right << "," << bottom << ")" << std::endl;

	// Belirtilen dikdörtgen alanı kırp
	FIBITMAP* cropped = FreeImage_Copy(dib, left, top, right, bottom);
	FreeImage_Unload(dib);

	if (!cropped) return false;

	bool result = FreeImage_Save(fif, cropped, output_path);
	FreeImage_Unload(cropped);

	return result;
}

// =============================================================================
// freeimage_example_complex - Gelişmiş İşlemler
// =============================================================================

bool freeimage_example_complex::adjust_brightness_contrast(const char* input_path, const char* output_path,
                                                            double brightness, double contrast)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Parlaklık ve kontrast ayarlanıyor..." << std::endl;
	std::cout << "Parlaklık: " << brightness << "%, Kontrast: " << contrast << "%" << std::endl;

	// Parlaklık ayarla (-100 ile +100 arası)
	bool success = FreeImage_AdjustBrightness(dib, brightness);

	// Kontrast ayarla (-100 ile +100 arası)
	if (success) {
		success = FreeImage_AdjustContrast(dib, contrast);
	}

	if (success) {
		success = FreeImage_Save(fif, dib, output_path);
	}

	FreeImage_Unload(dib);
	return success;
}

bool freeimage_example_complex::convert_to_grayscale(const char* input_path, const char* output_path)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Görüntü gri tonlamaya dönüştürülüyor..." << std::endl;

	// Gri tonlamaya dönüştür
	FIBITMAP* gray = FreeImage_ConvertToGreyscale(dib);
	FreeImage_Unload(dib);

	if (!gray) return false;

	bool result = FreeImage_Save(fif, gray, output_path);
	FreeImage_Unload(gray);

	return result;
}

bool freeimage_example_complex::convert_color_depth(const char* input_path, const char* output_path, int bits_per_pixel)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Renk derinliği dönüştürülüyor: " << FreeImage_GetBPP(dib)
	          << " bpp -> " << bits_per_pixel << " bpp" << std::endl;

	FIBITMAP* converted = nullptr;

	switch (bits_per_pixel) {
		case 4:
			converted = FreeImage_ConvertTo4Bits(dib);
			break;
		case 8:
			converted = FreeImage_ConvertTo8Bits(dib);
			break;
		case 16:
			converted = FreeImage_ConvertTo16Bits555(dib);
			break;
		case 24:
			converted = FreeImage_ConvertTo24Bits(dib);
			break;
		case 32:
			converted = FreeImage_ConvertTo32Bits(dib);
			break;
		default:
			std::cerr << "Desteklenmeyen bit derinliği: " << bits_per_pixel << std::endl;
			FreeImage_Unload(dib);
			return false;
	}

	FreeImage_Unload(dib);

	if (!converted) return false;

	bool result = FreeImage_Save(fif, converted, output_path);
	FreeImage_Unload(converted);

	return result;
}

bool freeimage_example_complex::apply_blur(const char* input_path, const char* output_path)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Bulanıklaştırma efekti uygulanıyor..." << std::endl;

	// 24 veya 32 bit'e dönüştür (blur için gerekli)
	FIBITMAP* temp = nullptr;
	if (FreeImage_GetBPP(dib) != 24 && FreeImage_GetBPP(dib) != 32) {
		temp = FreeImage_ConvertTo24Bits(dib);
		FreeImage_Unload(dib);
		dib = temp;
	}

	// Gaussian blur için 3x3 kernel tanımla
	double kernel[9] = {
		1.0/16, 2.0/16, 1.0/16,
		2.0/16, 4.0/16, 2.0/16,
		1.0/16, 2.0/16, 1.0/16
	};

	// Manuel blur uygulama (basitleştirilmiş)
	// FreeImage'da doğrudan blur için FreeImage_Rescale kullanarak küçültüp büyütme trick'i
	int width = FreeImage_GetWidth(dib);
	int height = FreeImage_GetHeight(dib);

	// Küçült ve tekrar büyüt (blur efekti verir)
	FIBITMAP* temp_small = FreeImage_Rescale(dib, width / 2, height / 2, FILTER_BILINEAR);
	FIBITMAP* blurred = FreeImage_Rescale(temp_small, width, height, FILTER_BILINEAR);

	FreeImage_Unload(temp_small);
	FreeImage_Unload(dib);

	if (!blurred) return false;

	bool result = FreeImage_Save(fif, blurred, output_path);
	FreeImage_Unload(blurred);

	return result;
}

bool freeimage_example_complex::apply_sharpen(const char* input_path, const char* output_path)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Keskinleştirme efekti uygulanıyor..." << std::endl;

	// 24 veya 32 bit'e dönüştür
	FIBITMAP* temp = nullptr;
	if (FreeImage_GetBPP(dib) != 24 && FreeImage_GetBPP(dib) != 32) {
		temp = FreeImage_ConvertTo24Bits(dib);
		FreeImage_Unload(dib);
		dib = temp;
	}

	// Manuel sharpen için kontrast artırma kullan
	// Sharpen efekti için önce brightness/contrast ayarla
	FIBITMAP* sharpened = FreeImage_Clone(dib);

	if (sharpened) {
		// Kontrast artırarak keskinleştirme efekti ver
		FreeImage_AdjustContrast(sharpened, 15.0);
		// Gamma ayarlama ile de keskinlik artırılabilir
		FreeImage_AdjustGamma(sharpened, 0.9);
	}

	FreeImage_Unload(dib);

	if (!sharpened) return false;

	bool result = FreeImage_Save(fif, sharpened, output_path);
	FreeImage_Unload(sharpened);

	return result;
}

bool freeimage_example_complex::invert_colors(const char* input_path, const char* output_path)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Renkler tersine çevriliyor (negatif)..." << std::endl;

	// Renkleri tersine çevir
	bool success = FreeImage_Invert(dib);

	if (success) {
		success = FreeImage_Save(fif, dib, output_path);
	}

	FreeImage_Unload(dib);
	return success;
}

bool freeimage_example_complex::apply_threshold(const char* input_path, const char* output_path, BYTE threshold)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Threshold uygulanıyor: " << (int)threshold << std::endl;

	// Önce gri tonlamaya dönüştür
	FIBITMAP* gray = FreeImage_ConvertToGreyscale(dib);
	FreeImage_Unload(dib);

	if (!gray) return false;

	// Threshold uygula
	FIBITMAP* thresholded = FreeImage_Threshold(gray, threshold);
	FreeImage_Unload(gray);

	if (!thresholded) return false;

	bool result = FreeImage_Save(fif, thresholded, output_path);
	FreeImage_Unload(thresholded);

	return result;
}

bool freeimage_example_complex::create_thumbnail(const char* input_path, const char* output_path, int max_size)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Thumbnail oluşturuluyor (maksimum boyut: " << max_size << "px)..." << std::endl;

	// Thumbnail oluştur (en-boy oranını korur)
	FIBITMAP* thumbnail = FreeImage_MakeThumbnail(dib, max_size, TRUE);
	FreeImage_Unload(dib);

	if (!thumbnail) return false;

	bool result = FreeImage_Save(fif, thumbnail, output_path);
	FreeImage_Unload(thumbnail);

	return result;
}

bool freeimage_example_complex::flip_image(const char* input_path, const char* output_path, bool horizontal)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Görüntü çevriliyor (" << (horizontal ? "yatay" : "dikey") << ")..." << std::endl;

	bool success;
	if (horizontal) {
		success = FreeImage_FlipHorizontal(dib);
	} else {
		success = FreeImage_FlipVertical(dib);
	}

	if (success) {
		success = FreeImage_Save(fif, dib, output_path);
	}

	FreeImage_Unload(dib);
	return success;
}

void freeimage_example_complex::calculate_histogram(const char* image_path)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(image_path);
	if (fif == FIF_UNKNOWN) return;

	FIBITMAP* dib = FreeImage_Load(fif, image_path);
	if (!dib) return;

	std::cout << "\n=== HİSTOGRAM BİLGİLERİ ===" << std::endl;

	// Her kanal için histogram hesapla
	DWORD histogram_red[256] = {0};
	DWORD histogram_green[256] = {0};
	DWORD histogram_blue[256] = {0};

	if (FreeImage_GetHistogram(dib, histogram_red, FICC_RED) &&
	    FreeImage_GetHistogram(dib, histogram_green, FICC_GREEN) &&
	    FreeImage_GetHistogram(dib, histogram_blue, FICC_BLUE)) {

		// En yüksek değerleri bul
		DWORD max_red = 0, max_green = 0, max_blue = 0;
		for (int i = 0; i < 256; i++) {
			if (histogram_red[i] > max_red) max_red = histogram_red[i];
			if (histogram_green[i] > max_green) max_green = histogram_green[i];
			if (histogram_blue[i] > max_blue) max_blue = histogram_blue[i];
		}

		std::cout << "Kırmızı kanal max piksel sayısı: " << max_red << std::endl;
		std::cout << "Yeşil kanal max piksel sayısı: " << max_green << std::endl;
		std::cout << "Mavi kanal max piksel sayısı: " << max_blue << std::endl;

		// Ortalama değerleri hesapla
		double avg_red = 0, avg_green = 0, avg_blue = 0;
		DWORD total_pixels = 0;

		for (int i = 0; i < 256; i++) {
			avg_red += histogram_red[i] * i;
			avg_green += histogram_green[i] * i;
			avg_blue += histogram_blue[i] * i;
			total_pixels += histogram_red[i];
		}

		if (total_pixels > 0) {
			avg_red /= total_pixels;
			avg_green /= total_pixels;
			avg_blue /= total_pixels;

			std::cout << "Ortalama Kırmızı: " << avg_red << std::endl;
			std::cout << "Ortalama Yeşil: " << avg_green << std::endl;
			std::cout << "Ortalama Mavi: " << avg_blue << std::endl;
		}
	}

	FreeImage_Unload(dib);
}

bool freeimage_example_complex::add_alpha_channel(const char* input_path, const char* output_path)
{
	FREE_IMAGE_FORMAT fif = FreeImageHelper::get_file_type(input_path);
	if (fif == FIF_UNKNOWN) return false;

	FIBITMAP* dib = FreeImage_Load(fif, input_path);
	if (!dib) return false;

	std::cout << "Alfa kanalı ekleniyor..." << std::endl;

	// 32-bit'e dönüştür (alfa kanalı ekler)
	FIBITMAP* rgba = FreeImage_ConvertTo32Bits(dib);
	FreeImage_Unload(dib);

	if (!rgba) return false;

	// PNG olarak kaydet (alfa kanalını destekler)
	bool result = FreeImage_Save(FIF_PNG, rgba, output_path);
	FreeImage_Unload(rgba);

	return result;
}

bool freeimage_example_complex::composite_images(const char* foreground, const char* background, const char* output_path)
{
	// Ön plan görüntüsünü yükle
	FREE_IMAGE_FORMAT fif_fg = FreeImageHelper::get_file_type(foreground);
	FIBITMAP* fg = FreeImage_Load(fif_fg, foreground);
	if (!fg) return false;

	// Arka plan görüntüsünü yükle
	FREE_IMAGE_FORMAT fif_bg = FreeImageHelper::get_file_type(background);
	FIBITMAP* bg = FreeImage_Load(fif_bg, background);
	if (!bg) {
		FreeImage_Unload(fg);
		return false;
	}

	std::cout << "Görüntüler birleştiriliyor..." << std::endl;

	// Arka planı 24-bit'e dönüştür
	FIBITMAP* bg24 = FreeImage_ConvertTo24Bits(bg);
	FreeImage_Unload(bg);

	// Ön planı arka planın üzerine yapıştır
	bool success = FreeImage_Paste(bg24, fg, 0, 0, 256);

	if (success) {
		success = FreeImage_Save(FIF_PNG, bg24, output_path);
	}

	FreeImage_Unload(fg);
	FreeImage_Unload(bg24);

	return success;
}
