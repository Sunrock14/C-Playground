#pragma once

// ICU Temel Include'lar
#include <unicode/unistr.h>      // UnicodeString
#include <unicode/locid.h>       // Locale
#include <unicode/datefmt.h>     // DateFormat
#include <unicode/numfmt.h>      // NumberFormat
#include <unicode/decimfmt.h>    // DecimalFormat
#include <unicode/smpdtfmt.h>    // SimpleDateFormat
#include <unicode/calendar.h>    // Calendar
#include <unicode/timezone.h>    // TimeZone
#include <unicode/coll.h>        // Collator (sıralama)
#include <unicode/brkiter.h>     // BreakIterator
#include <unicode/regex.h>       // RegexMatcher
#include <unicode/stsearch.h>    // StringSearch
#include <unicode/translit.h>    // Transliterator
#include <unicode/msgfmt.h>      // MessageFormat
#include <unicode/plurrule.h>    // PluralRules
#include <unicode/listformatter.h> // ListFormatter
#include <unicode/normalizer2.h> // Normalizer
#include <unicode/uchar.h>       // Karakter özellikleri
#include <unicode/ucnv.h>        // Converter (UTF-8/16)
#include <unicode/measfmt.h>     // MeasureFormat
#include <unicode/measure.h>     // Measure
#include <unicode/curramt.h>     // CurrencyAmount

namespace icu_usage {

    // 1. UnicodeString Temel İşlemler
    void unicode_string_basics();

    // 2. UTF-8 ve UTF-16 Dönüşümleri
    void utf_conversions();

    // 3. Karakter Büyük/Küçük Harf Dönüşümleri
    void case_conversions();

    // 4. Unicode Normalizasyon (NFC, NFD, NFKC, NFKD)
    void normalization_example();

    // 5. Karakter Özellikleri (Script, Category)
    void character_properties();

    // 6. Locale İşlemleri
    void locale_operations();

    // 7. Tarih/Zaman Formatları
    void date_formatting();

    // 8. Sayı Formatları
    void number_formatting();

    // 9. Para Birimi Formatları
    void currency_formatting();

    // 10. Yüzde Formatları
    void percentage_formatting();

    // 11. Relative Date/Time ("2 gün önce")
    void relative_datetime();

    // 12. Collation (Sıralama/Karşılaştırma)
    void collation_example();

    // 13. BreakIterator (Kelime/Cümle Sınırları)
    void break_iterator_example();

    // 14. Unicode Regex
    void regex_example();

    // 15. Metin Arama (StringSearch)
    void string_search_example();

    // 16. Transliteration (Harf Dönüşümleri)
    void transliteration_example();

    // 17. MessageFormat (Parametreli Mesajlar)
    void message_format_example();

    // 18. PluralRules (Çoğul Kuralları)
    void plural_rules_example();

    // 19. Calendar İşlemleri
    void calendar_operations();

    // 20. TimeZone Dönüşümleri
    void timezone_operations();

    // 21. List Formatting
    void list_formatting();

    // 22. Measurement Units (Birim Formatlama)
    void measurement_units();

    // Tüm örnekleri çalıştır
    void run_all_examples();
}
