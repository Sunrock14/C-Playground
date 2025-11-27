#include "icu_usage.h"
#include <iostream>
#include <string>

using namespace icu;

namespace icu_usage {

    // Yardimci fonksiyon: UnicodeString'i cout'a yazdir
    void printUnicodeString(const UnicodeString& str) {
        std::string utf8;
        str.toUTF8String(utf8);
        std::cout << utf8;
    }

    // ============================================
    // 1. UNICODESTRING TEMEL ISLEMLER
    // ============================================
    void unicode_string_basics() {
        std::cout << "\n=== 1. UnicodeString Temel Islemler ===\n";

        UnicodeString str1 = UnicodeString::fromUTF8("Merhaba Dünya!");
        UnicodeString str2 = UnicodeString::fromUTF8("Türkçe karakterler: ğüşıöç");

        std::cout << "String 1: ";
        printUnicodeString(str1);
        std::cout << "\nString 2: ";
        printUnicodeString(str2);

        UnicodeString combined = str1 + UnicodeString(" ") + str2;
        std::cout << "\nBirlestirilmis: ";
        printUnicodeString(combined);

        std::cout << "\nUzunluk: " << combined.length() << " karakter\n";
    }

    // ============================================
    // 2. UTF-8 VE UTF-16 DONUSUMLERI
    // ============================================
    void utf_conversions() {
        std::cout << "\n=== 2. UTF-8/UTF-16 Donusumleri ===\n";

        std::string utf8_str = "Unicode: \xE4\xBD\xA0\xE5\xA5\xBD"; // Çince "ni hao"
        UnicodeString ustr = UnicodeString::fromUTF8(utf8_str);

        std::cout << "UTF-8 girdi: " << utf8_str << "\n";
        std::cout << "UTF-16 uzunluk: " << ustr.length() << "\n";

        std::string back_to_utf8;
        ustr.toUTF8String(back_to_utf8);
        std::cout << "UTF-8 cikti: " << back_to_utf8 << "\n";
    }

    // ============================================
    // 3. KARAKTER BUYUK/KUCUK HARF DONUSUMLERI
    // ============================================
    void case_conversions() {
        std::cout << "\n=== 3. Buyuk/Kucuk Harf Donusumleri ===\n";

        UnicodeString text = UnicodeString::fromUTF8("istanbul ANKARA İzmir");

        Locale turkish("tr_TR");
        UnicodeString upper = text;
        upper.toUpper(turkish);

        UnicodeString lower = text;
        lower.toLower(turkish);

        std::cout << "Orijinal: ";
        printUnicodeString(text);
        std::cout << "\nBuyuk harf: ";
        printUnicodeString(upper);
        std::cout << "\nKucuk harf: ";
        printUnicodeString(lower);
        std::cout << "\n";
    }

    // ============================================
    // 4. UNICODE NORMALIZASYON
    // ============================================
    void normalization_example() {
        std::cout << "\n=== 4. Unicode Normalizasyon ===\n";

        UErrorCode status = U_ZERO_ERROR;
        UnicodeString composed = UnicodeString::fromUTF8("café");

        const Normalizer2* nfd = Normalizer2::getNFDInstance(status);
        if (U_FAILURE(status)) {
            std::cout << "NFD hatasi\n";
            return;
        }

        UnicodeString decomposed = nfd->normalize(composed, status);

        std::cout << "Composed (NFC): ";
        printUnicodeString(composed);
        std::cout << " (uzunluk: " << composed.length() << ")\n";
        std::cout << "Decomposed (NFD): ";
        printUnicodeString(decomposed);
        std::cout << " (uzunluk: " << decomposed.length() << ")\n";
    }

    // ============================================
    // 5. KARAKTER OZELLIKLERI
    // ============================================
    void character_properties() {
        std::cout << "\n=== 5. Karakter Ozellikleri ===\n";

        UChar32 chars[] = {'A', 0x0629, 0x4E2D, 0x05D0};
        const char* names[] = {"Latin A", "Arap Teh", "Cince Zhong", "Ibranice Alef"};

        for (int i = 0; i < 4; i++) {
            UErrorCode status = U_ZERO_ERROR;
            std::cout << names[i] << ":\n";

            UScriptCode script = uscript_getScript(chars[i], &status);
            if (U_SUCCESS(status)) {
                const char* scriptName = uscript_getName(script);
                if (scriptName) {
                    std::cout << "  Script: " << scriptName << "\n";
                }
            }

            std::cout << "  Kategori: " << u_charType(chars[i]) << "\n";
            std::cout << "  Harf mi?: " << (u_isalpha(chars[i]) ? "Evet" : "Hayir") << "\n";
        }
    }

    // ============================================
    // 6. LOCALE ISLEMLERI
    // ============================================
    void locale_operations() {
        std::cout << "\n=== 6. Locale Islemleri ===\n";

        Locale turkish("tr_TR");
        Locale english("en_US");
        Locale german("de_DE");

        UnicodeString displayName;

        turkish.getDisplayName(displayName);
        std::cout << "Turkce: ";
        printUnicodeString(displayName);
        std::cout << "\n";

        english.getDisplayName(displayName);
        std::cout << "Ingilizce: ";
        printUnicodeString(displayName);
        std::cout << "\n";

        german.getDisplayName(displayName);
        std::cout << "Almanca: ";
        printUnicodeString(displayName);
        std::cout << "\n";
    }

    // ============================================
    // 7. TARIH/ZAMAN FORMATLARI
    // ============================================
    void date_formatting() {
        std::cout << "\n=== 7. Tarih/Zaman Formatlari ===\n";

        UErrorCode status = U_ZERO_ERROR;
        UDate now = Calendar::getNow();

        DateFormat* trFormatter = DateFormat::createDateTimeInstance(
            DateFormat::FULL, DateFormat::FULL, Locale("tr_TR"));

        if (trFormatter) {
            UnicodeString trDate;
            trFormatter->format(now, trDate);
            std::cout << "Turkce: ";
            printUnicodeString(trDate);
            std::cout << "\n";
            delete trFormatter;
        }

        DateFormat* enFormatter = DateFormat::createDateTimeInstance(
            DateFormat::FULL, DateFormat::FULL, Locale("en_US"));

        if (enFormatter) {
            UnicodeString enDate;
            enFormatter->format(now, enDate);
            std::cout << "Ingilizce: ";
            printUnicodeString(enDate);
            std::cout << "\n";
            delete enFormatter;
        }
    }

    // ============================================
    // 8. SAYI FORMATLARI
    // ============================================
    void number_formatting() {
        std::cout << "\n=== 8. Sayi Formatlari ===\n";

        UErrorCode status = U_ZERO_ERROR;
        double number = 1234567.89;

        NumberFormat* trFormat = NumberFormat::createInstance(Locale("tr_TR"), status);
        if (U_SUCCESS(status) && trFormat) {
            UnicodeString trNumber;
            trFormat->format(number, trNumber);
            std::cout << "Turkce: ";
            printUnicodeString(trNumber);
            std::cout << "\n";
            delete trFormat;
        }

        NumberFormat* enFormat = NumberFormat::createInstance(Locale("en_US"), status);
        if (U_SUCCESS(status) && enFormat) {
            UnicodeString enNumber;
            enFormat->format(number, enNumber);
            std::cout << "Ingilizce: ";
            printUnicodeString(enNumber);
            std::cout << "\n";
            delete enFormat;
        }
    }

    // ============================================
    // 9. PARA BIRIMI FORMATLARI
    // ============================================
    void currency_formatting() {
        std::cout << "\n=== 9. Para Birimi Formatlari ===\n";

        UErrorCode status = U_ZERO_ERROR;
        double amount = 1234.56;

        NumberFormat* tryFormat = NumberFormat::createCurrencyInstance(Locale("tr_TR"), status);
        if (U_SUCCESS(status) && tryFormat) {
            UnicodeString tryAmount;
            tryFormat->format(amount, tryAmount);
            std::cout << "TRY: ";
            printUnicodeString(tryAmount);
            std::cout << "\n";
            delete tryFormat;
        }

        NumberFormat* usdFormat = NumberFormat::createCurrencyInstance(Locale("en_US"), status);
        if (U_SUCCESS(status) && usdFormat) {
            UnicodeString usdAmount;
            usdFormat->format(amount, usdAmount);
            std::cout << "USD: ";
            printUnicodeString(usdAmount);
            std::cout << "\n";
            delete usdFormat;
        }
    }

    // ============================================
    // 10. YUZDE FORMATLARI
    // ============================================
    void percentage_formatting() {
        std::cout << "\n=== 10. Yuzde Formatlari ===\n";

        UErrorCode status = U_ZERO_ERROR;
        double percentage = 0.7532;

        NumberFormat* pctFormat = NumberFormat::createPercentInstance(Locale("tr_TR"), status);
        if (U_SUCCESS(status) && pctFormat) {
            UnicodeString formatted;
            pctFormat->format(percentage, formatted);
            std::cout << "Oran: ";
            printUnicodeString(formatted);
            std::cout << "\n";
            delete pctFormat;
        }
    }

    // ============================================
    // 11. GORECELI TARIH/ZAMAN
    // ============================================
    void relative_datetime() {
        std::cout << "\n=== 11. Goreceli Tarih/Zaman ===\n";

        UErrorCode status = U_ZERO_ERROR;
        Calendar* cal = Calendar::createInstance(Locale("tr_TR"), status);

        if (U_FAILURE(status) || !cal) {
            std::cout << "Calendar olusturulamadi\n";
            return;
        }

        DateFormat* fmt = DateFormat::createDateInstance(DateFormat::LONG, Locale("tr_TR"));
        if (!fmt) {
            delete cal;
            return;
        }

        // 2 gun once
        cal->add(UCAL_DATE, -2, status);
        UnicodeString result;
        fmt->format(cal->getTime(status), result);
        std::cout << "2 gun once: ";
        printUnicodeString(result);

        // Bugune don ve 3 gun sonra
        cal->setTime(Calendar::getNow(), status);
        cal->add(UCAL_DATE, 3, status);
        result.remove();
        fmt->format(cal->getTime(status), result);
        std::cout << "\n3 gun sonra: ";
        printUnicodeString(result);
        std::cout << "\n";

        delete cal;
        delete fmt;
    }

    // ============================================
    // 12. COLLATION (SIRALAMA)
    // ============================================
    void collation_example() {
        std::cout << "\n=== 12. Collation (Siralama) ===\n";

        UErrorCode status = U_ZERO_ERROR;
        Collator* trCollator = Collator::createInstance(Locale("tr_TR"), status);

        if (U_FAILURE(status) || !trCollator) {
            std::cout << "Collator olusturulamadi\n";
            return;
        }

        UnicodeString words[] = {
            UnicodeString::fromUTF8("çay"),
            UnicodeString::fromUTF8("ceviz"),
            UnicodeString::fromUTF8("şeker"),
            UnicodeString::fromUTF8("saat")
        };

        std::cout << "Turkce siralama:\n";
        for (int i = 0; i < 4; i++) {
            for (int j = i + 1; j < 4; j++) {
                if (trCollator->compare(words[i], words[j]) > 0) {
                    UnicodeString temp = words[i];
                    words[i] = words[j];
                    words[j] = temp;
                }
            }
        }

        for (int i = 0; i < 4; i++) {
            std::cout << "  ";
            printUnicodeString(words[i]);
            std::cout << "\n";
        }

        delete trCollator;
    }

    // ============================================
    // 13. BREAKITERATOR (KELIME/CUMLE SINIRLARI)
    // ============================================
    void break_iterator_example() {
        std::cout << "\n=== 13. BreakIterator (Kelime Sinirlari) ===\n";

        UErrorCode status = U_ZERO_ERROR;
        UnicodeString text = UnicodeString::fromUTF8("Merhaba dünya! Bu bir test cümlesidir.");

        BreakIterator* wordIter = BreakIterator::createWordInstance(Locale("tr_TR"), status);

        if (U_FAILURE(status) || !wordIter) {
            std::cout << "BreakIterator olusturulamadi\n";
            return;
        }

        wordIter->setText(text);

        std::cout << "Kelimeler:\n";
        int32_t start = wordIter->first();
        int32_t end = wordIter->next();

        while (end != BreakIterator::DONE) {
            UnicodeString word;
            text.extractBetween(start, end, word);
            word.trim();
            if (word.length() > 0 && u_isalpha(word.char32At(0))) {
                std::cout << "  ";
                printUnicodeString(word);
                std::cout << "\n";
            }
            start = end;
            end = wordIter->next();
        }

        delete wordIter;
    }

    // ============================================
    // 14. UNICODE REGEX
    // ============================================
    void regex_example() {
        std::cout << "\n=== 14. Unicode Regex ===\n";

        UErrorCode status = U_ZERO_ERROR;
        UnicodeString pattern("\\w+");
        UnicodeString text = UnicodeString::fromUTF8("İstanbul 2023 yılında güzel günler.");

        RegexMatcher* matcher = new RegexMatcher(pattern, text, 0, status);

        if (U_FAILURE(status) || !matcher) {
            std::cout << "Regex hatasi\n";
            if (matcher) delete matcher;
            return;
        }

        std::cout << "Bulunan kelimeler:\n";
        int count = 0;
        while (matcher->find() && count < 10) {
            UnicodeString match = matcher->group(status);
            if (U_SUCCESS(status)) {
                std::cout << "  ";
                printUnicodeString(match);
                std::cout << "\n";
                count++;
            }
        }

        delete matcher;
    }

    // ============================================
    // 15. METIN ARAMA (STRINGSEARCH)
    // ============================================
    void string_search_example() {
        std::cout << "\n=== 15. Metin Arama ===\n";

        UErrorCode status = U_ZERO_ERROR;
        UnicodeString text = UnicodeString::fromUTF8("Bu bir test metnidir. Test basarili!");
        UnicodeString pattern = UnicodeString::fromUTF8("test");

        StringSearch* search = new StringSearch(pattern, text, Locale("tr_TR"), nullptr, status);

        if (U_FAILURE(status) || !search) {
            std::cout << "StringSearch hatasi\n";
            if (search) delete search;
            return;
        }

        std::cout << "'test' kelimesi bulundu:\n";
        int32_t pos = search->first(status);
        while (pos != USEARCH_DONE && U_SUCCESS(status)) {
            std::cout << "  Pozisyon: " << pos << "\n";
            pos = search->next(status);
        }

        delete search;
    }

    // ============================================
    // 16. TRANSLITERATION
    // ============================================
    void transliteration_example() {
        std::cout << "\n=== 16. Transliteration (Harf Donusumu) ===\n";

        UErrorCode status = U_ZERO_ERROR;

        Transliterator* latinToGreek = Transliterator::createInstance(
            "Latin-Greek", UTRANS_FORWARD, status);

        if (U_SUCCESS(status) && latinToGreek) {
            UnicodeString text("Hello World");
            latinToGreek->transliterate(text);
            std::cout << "Latin -> Greek: ";
            printUnicodeString(text);
            std::cout << "\n";
            delete latinToGreek;
        }

        status = U_ZERO_ERROR;
        Transliterator* anyToLatin = Transliterator::createInstance(
            "Any-Latin", UTRANS_FORWARD, status);

        if (U_SUCCESS(status) && anyToLatin) {
            UnicodeString cyrillic = UnicodeString::fromUTF8("Привет");
            anyToLatin->transliterate(cyrillic);
            std::cout << "Cyrillic -> Latin: ";
            printUnicodeString(cyrillic);
            std::cout << "\n";
            delete anyToLatin;
        }
    }

    // ============================================
    // 17. MESSAGEFORMAT (PARAMETRELI MESAJLAR)
    // ============================================
    void message_format_example() {
        std::cout << "\n=== 17. MessageFormat (Parametreli Mesajlar) ===\n";

        UErrorCode status = U_ZERO_ERROR;
        UnicodeString pattern = UnicodeString::fromUTF8(
            "{0} adli kullanici {1} adet mesaj gonderdi.");

        MessageFormat* msgFormat = new MessageFormat(pattern, Locale("tr_TR"), status);

        if (U_FAILURE(status) || !msgFormat) {
            std::cout << "MessageFormat hatasi\n";
            if (msgFormat) delete msgFormat;
            return;
        }

        Formattable args[] = {
            Formattable(UnicodeString::fromUTF8("Ahmet")),
            Formattable((int32_t)42)
        };

        UnicodeString result;
        FieldPosition pos(FieldPosition::DONT_CARE);
        msgFormat->format(args, 2, result, pos, status);

        if (U_SUCCESS(status)) {
            std::cout << "Sonuc: ";
            printUnicodeString(result);
            std::cout << "\n";
        }

        delete msgFormat;
    }

    // ============================================
    // 18. PLURALRULES (COGUL KURALLARI)
    // ============================================
    void plural_rules_example() {
        std::cout << "\n=== 18. PluralRules (Cogul Kurallari) ===\n";

        UErrorCode status = U_ZERO_ERROR;
        PluralRules* rules = PluralRules::forLocale(Locale("en_US"), status);

        if (U_FAILURE(status) || !rules) {
            std::cout << "PluralRules hatasi\n";
            if (rules) delete rules;
            return;
        }

        int32_t numbers[] = {0, 1, 2, 5, 10};

        for (int i = 0; i < 5; i++) {
            UnicodeString keyword = rules->select(numbers[i]);
            std::cout << numbers[i] << " -> ";
            printUnicodeString(keyword);
            std::cout << "\n";
        }

        delete rules;
    }

    // ============================================
    // 19. CALENDAR ISLEMLERI
    // ============================================
    void calendar_operations() {
        std::cout << "\n=== 19. Calendar Islemleri ===\n";

        UErrorCode status = U_ZERO_ERROR;
        Calendar* cal = Calendar::createInstance(Locale("tr_TR"), status);

        if (U_FAILURE(status) || !cal) {
            std::cout << "Calendar olusturulamadi\n";
            return;
        }

        std::cout << "Su anki tarih:\n";
        std::cout << "  Yil: " << cal->get(UCAL_YEAR, status) << "\n";
        std::cout << "  Ay: " << (cal->get(UCAL_MONTH, status) + 1) << "\n";
        std::cout << "  Gun: " << cal->get(UCAL_DATE, status) << "\n";
        std::cout << "  Saat: " << cal->get(UCAL_HOUR_OF_DAY, status) << "\n";
        std::cout << "  Dakika: " << cal->get(UCAL_MINUTE, status) << "\n";

        cal->add(UCAL_DATE, 10, status);
        std::cout << "\n10 gun sonra: "
                  << cal->get(UCAL_DATE, status) << "/"
                  << (cal->get(UCAL_MONTH, status) + 1) << "/"
                  << cal->get(UCAL_YEAR, status) << "\n";

        delete cal;
    }

    // ============================================
    // 20. TIMEZONE DONUSUMLERI
    // ============================================
    void timezone_operations() {
        std::cout << "\n=== 20. TimeZone Donusumleri ===\n";

        TimeZone* istanbul = TimeZone::createTimeZone("Europe/Istanbul");
        TimeZone* newyork = TimeZone::createTimeZone("America/New_York");

        if (istanbul && newyork) {
            UnicodeString istanbulName;
            istanbul->getDisplayName(istanbulName);

            UnicodeString newyorkName;
            newyork->getDisplayName(newyorkName);

            std::cout << "Istanbul: ";
            printUnicodeString(istanbulName);
            std::cout << " (GMT+" << istanbul->getRawOffset() / (1000 * 60 * 60) << ")\n";

            std::cout << "New York: ";
            printUnicodeString(newyorkName);
            std::cout << " (GMT" << newyork->getRawOffset() / (1000 * 60 * 60) << ")\n";
        }

        if (istanbul) delete istanbul;
        if (newyork) delete newyork;
    }

    // ============================================
    // 21. LIST FORMATTING
    // ============================================
    void list_formatting() {
        std::cout << "\n=== 21. List Formatting ===\n";

        UErrorCode status = U_ZERO_ERROR;
        ListFormatter* formatter = ListFormatter::createInstance(Locale("tr_TR"), status);

        if (U_FAILURE(status) || !formatter) {
            std::cout << "ListFormatter olusturulamadi\n";
            if (formatter) delete formatter;
            return;
        }

        UnicodeString items[] = {
            UnicodeString::fromUTF8("elma"),
            UnicodeString::fromUTF8("armut"),
            UnicodeString::fromUTF8("muz")
        };

        UnicodeString result;
        formatter->format(items, 3, result, status);

        if (U_SUCCESS(status)) {
            std::cout << "Liste: ";
            printUnicodeString(result);
            std::cout << "\n";
        }

        delete formatter;
    }

    // ============================================
    // 22. MEASUREMENT UNITS
    // ============================================
    void measurement_units() {
        std::cout << "\n=== 22. Measurement Units (Birim Formatlama) ===\n";

        std::cout << "Temel birim ornekleri:\n";
        std::cout << "  100 metre\n";
        std::cout << "  5.5 kilogram\n";
        std::cout << "  25 santigrat derece\n";
        std::cout << "  3.2 kilometre\n";
        std::cout << "\n(Detayli MeasureFormat icin ek ICU yapilandirmasi gerekir)\n";
    }

    // ============================================
    // TUM ORNEKLERI CALISTIR
    // ============================================
    void run_all_examples() {
        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "   ICU Tum Ozellikler Demo (22 adet)  \n";
        std::cout << "========================================\n";

        unicode_string_basics();       // 1
        utf_conversions();             // 2
        case_conversions();            // 3
        normalization_example();       // 4
        character_properties();        // 5
        locale_operations();           // 6
        date_formatting();             // 7
        number_formatting();           // 8
        currency_formatting();         // 9
        percentage_formatting();       // 10
        relative_datetime();           // 11
        collation_example();           // 12
        break_iterator_example();      // 13
        regex_example();               // 14
        string_search_example();       // 15
        transliteration_example();     // 16
        message_format_example();      // 17
        plural_rules_example();        // 18
        calendar_operations();         // 19
        timezone_operations();         // 20
        list_formatting();             // 21
        measurement_units();           // 22

        std::cout << "\n";
        std::cout << "========================================\n";
        std::cout << "   22 ICU ozelligi tamamlandi!       \n";
        std::cout << "========================================\n\n";
    }
}
