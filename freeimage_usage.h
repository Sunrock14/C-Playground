#pragma once
#include <FreeImage.h>
#include <string>
#include <iostream>

namespace freeimage_usage
{
	// Temel görüntü işleme fonksiyonları
	class freeimage_usage_basic
	{
	public:
		// Görüntü yükleme ve kaydetme
		static bool load_and_save_image(const char* input_path, const char* output_path);

		// Görüntü formatı dönüştürme
		static bool convert_image_format(const char* input_path, const char* output_path, FREE_IMAGE_FORMAT format);

		// Görüntü bilgilerini alma
		static void print_image_info(const char* image_path);

		// Görüntü boyutlandırma
		static bool resize_image(const char* input_path, const char* output_path, int new_width, int new_height);

		// Görüntü döndürme
		static bool rotate_image(const char* input_path, const char* output_path, double angle);

		// Görüntü kırpma
		static bool crop_image(const char* input_path, const char* output_path, int left, int top, int right, int bottom);
	};

	// Gelişmiş görüntü işleme fonksiyonları
	class freeimage_example_complex
	{
	public:
		// Parlaklık ve kontrast ayarlama
		static bool adjust_brightness_contrast(const char* input_path, const char* output_path, double brightness, double contrast);

		// Renk dönüşümleri (RGB -> Grayscale, RGB -> HSL, vb.)
		static bool convert_to_grayscale(const char* input_path, const char* output_path);
		static bool convert_color_depth(const char* input_path, const char* output_path, int bits_per_pixel);

		// Görüntü filtreleme
		static bool apply_blur(const char* input_path, const char* output_path);
		static bool apply_sharpen(const char* input_path, const char* output_path);

		// Piksel manipülasyonu
		static bool invert_colors(const char* input_path, const char* output_path);
		static bool apply_threshold(const char* input_path, const char* output_path, BYTE threshold);

		// Çoklu görüntü işlemleri
		static bool create_thumbnail(const char* input_path, const char* output_path, int max_size);
		static bool flip_image(const char* input_path, const char* output_path, bool horizontal);

		// Histogram ve istatistikler
		static void calculate_histogram(const char* image_path);

		// Alfa kanal işlemleri
		static bool add_alpha_channel(const char* input_path, const char* output_path);
		static bool composite_images(const char* foreground, const char* background, const char* output_path);
	};

	// Yardımcı fonksiyonlar
	class FreeImageHelper
	{
	public:
		static void initialize();
		static void deinitialize();
		static FREE_IMAGE_FORMAT get_file_type(const char* filename);
		static const char* get_format_name(FREE_IMAGE_FORMAT format);
	};
}

