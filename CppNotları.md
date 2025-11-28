# Cpp Notları

### Cpp Static Library vs Shared Library

C++’ta static library(.lib / .a) ve shared(dynamic) library(.dll / .so) arasındaki temel farklar şunlardır :

✅ Static Library(Statik Kütüphane)

Derleme sırasında programa gömülür.

Üretilen çalıştırılabilir dosya(.exe) kütüphaneyi içinde taşır → büyük olur.

Çalıştırırken ayrıca DLL / SO dosyasına ihtiyaç yoktur.

Daha hızlı açılır çünkü yükleme yok.

Kütüphane güncellendiğinde program yeniden derlenmelidir.

Birden fazla program kullanırsa kod her birine kopyalandığı için RAM kullanımı artar.

🔄 Shared Library(Paylaşımlı / Dinamik Kütüphane)

Çalışma zamanında(runtime) yüklenir.

Uygulama küçük olur, kütüphane ayrı dosyadır.

Program çalışırken.dll / .so dosyası bulunmak zorundadır.

Kütüphane güncellenirse(ABI uyumluysa) program yeniden derlemeden yeni sürümü kullanabilir.

Birden fazla program aynı DLL / SO’yu kullanır → RAM’de tek kopya çalışır(memory - efficient).

Açılışta biraz daha yavaştır çünkü OS loader yükler.

Özet Tablo
Özellik	Static Library	Shared Library
Ne zaman bağlanır ? Compile time	Runtime
Çalışexe boyutu	Büyük	Küçük
Ayrı dosya gerekir mi ? ❌ Hayır	✅ Evet
Güncelleme sonrası yeniden derleme	✅ Gerekir	❌ ABI uyumluysa gerekmez
RAM kullanımı	Yüksek(her programda kopya)	Düşük(tek kopya paylaşılır)
Performans	Loader olmadığı için biraz daha iyi	Biraz daha düşük
Kısaca :

Tek dosya, taşınabilirlik, maksimum hız istiyorsan → Static

Güncellenebilir, paylaşımlı, hafif uygulama istiyorsan → Shared


### C++ Önişlemci (Preprocessor) Direktifleri

C++'ta `#define`, `#ifdef`, `#endif` gibi direktifler **önişlemci (preprocessor)** komutlarıdır. Kod derlenmeden önce çalışır ve kaynak kodunu manipüle ederler.

## Temel Önişlemci Direktifleri

### `#define` — Makro veya sabit tanımlar
```cpp
#define PI 3.14159
#define MAX_SIZE 100
#define SQUARE(x) ((x) * (x))

double alan = PI * r * r;      // Derleme öncesi: 3.14159 * r * r olur
int sonuc = SQUARE(5);         // ((5) * (5)) = 25
```

### `#ifdef` / `#ifndef` / `#endif` — Koşullu derleme sağlar
```cpp
#define DEBUG

#ifdef DEBUG
    cout << "Debug modu aktif" << endl;  // Bu satır derlenir
#endif

#ifndef RELEASE
    cout << "Release tanımlı değil" << endl;  // Bu da derlenir
#endif
```

### `#if` / `#elif` / `#else` — Daha karmaşık koşullar
```cpp
#define VERSION 2

#if VERSION == 1
    // Versiyon 1 kodu
#elif VERSION == 2
    // Versiyon 2 kodu
#else
    // Diğer versiyonlar
#endif
```

## Yaygın Kullanım Senaryoları

### Header Guard (Çoklu dahil etmeyi önler)
```cpp
#ifndef MYHEADER_H
#define MYHEADER_H

// Header içeriği buraya

#endif
```

### Platform Bağımlı Kod
```cpp
#ifdef _WIN32
    #include <windows.h>
#elif __linux__
    #include <unistd.h>
#endif
```

### Debug/Release Ayrımı
```cpp
#ifdef NDEBUG
    // Release modunda çalışacak kod
#else
    // Debug modunda çalışacak kod
#endif
```

-- Bu direktifler derleme sürecini kontrol etmek, platform uyumluluğu sağlamak ve tekrarlı kod dahil etmeyi engellemek için kullanılır.