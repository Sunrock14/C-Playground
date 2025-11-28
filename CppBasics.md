# C++ Kapsamlı Rehber

## İçindekiler

1. [Giriş](#giriş)
2. [Temel Sözdizimi](#temel-sözdizimi)
3. [Veri Tipleri](#veri-tipleri)
4. [Değişkenler ve Sabitler](#değişkenler-ve-sabitler)
5. [Operatörler](#operatörler)
6. [Kontrol Yapıları](#kontrol-yapıları)
7. [Döngüler](#döngüler)
8. [Fonksiyonlar](#fonksiyonlar)
9. [Diziler ve Vektörler](#diziler-ve-vektörler)
10. [Pointerlar (İşaretçiler)](#pointerlar-i̇şaretçiler)
11. [Referanslar](#referanslar)
12. [Stringler](#stringler)
13. [Yapılar (Struct)](#yapılar-struct)
14. [Sınıflar ve OOP](#sınıflar-ve-oop)
15. [Kalıtım (Inheritance)](#kalıtım-inheritance)
16. [Polimorfizm](#polimorfizm)
17. [Şablonlar (Templates)](#şablonlar-templates)
18. [İstisna Yönetimi (Exception Handling)](#i̇stisna-yönetimi-exception-handling)
19. [Dosya İşlemleri](#dosya-i̇şlemleri)
20. [STL (Standard Template Library)](#stl-standard-template-library)
21. [Bellek Yönetimi](#bellek-yönetimi)
22. [Önişlemci Direktifleri](#önişlemci-direktifleri)
23. [Modern C++ Özellikleri (C++11/14/17/20)](#modern-c-özellikleri)
24. [İyi Pratikler](#i̇yi-pratikler)

---

## Giriş

C++, Bjarne Stroustrup tarafından 1979'da geliştirilmeye başlanan, C dilinin üzerine nesne yönelimli programlama (OOP) özellikleri eklenmiş güçlü bir programlama dilidir.

### İlk Program

```cpp
#include <iostream>

int main() {
    std::cout << "Merhaba Dünya!" << std::endl;
    return 0;
}
```

### Derleme ve Çalıştırma

```bash
# GCC ile derleme
g++ -o program program.cpp

# Çalıştırma
./program

# C++17 standardı ile derleme
g++ -std=c++17 -o program program.cpp
```

---

## Temel Sözdizimi

### Yorum Satırları

```cpp
// Tek satırlık yorum

/*
   Çok satırlı
   yorum bloğu
*/
```

### Namespace Kullanımı

```cpp
#include <iostream>

// Yöntem 1: Her seferinde std:: kullanmak
std::cout << "Merhaba" << std::endl;

// Yöntem 2: using direktifi
using namespace std;
cout << "Merhaba" << endl;

// Yöntem 3: Spesifik using (önerilen)
using std::cout;
using std::endl;
cout << "Merhaba" << endl;
```

### Giriş/Çıkış İşlemleri

```cpp
#include <iostream>
using namespace std;

int main() {
    int sayi;
    string isim;

    // Çıkış
    cout << "Adınızı girin: ";
    
    // Giriş
    cin >> isim;
    
    cout << "Bir sayı girin: ";
    cin >> sayi;

    // Satır okuma (boşluklu)
    cin.ignore(); // Önceki newline karakterini temizle
    getline(cin, isim);

    return 0;
}
```

---

## Veri Tipleri

### Temel Veri Tipleri

| Tip | Boyut | Aralık |
|-----|-------|--------|
| `bool` | 1 byte | true/false |
| `char` | 1 byte | -128 ile 127 |
| `short` | 2 byte | -32,768 ile 32,767 |
| `int` | 4 byte | -2,147,483,648 ile 2,147,483,647 |
| `long` | 4-8 byte | Platforma bağlı |
| `long long` | 8 byte | -9,223,372,036,854,775,808 ile 9,223,372,036,854,775,807 |
| `float` | 4 byte | ~7 ondalık hassasiyet |
| `double` | 8 byte | ~15 ondalık hassasiyet |
| `long double` | 8-16 byte | ~19 ondalık hassasiyet |

### İşaretsiz (Unsigned) Tipler

```cpp
unsigned int    sayi1 = 100;     // 0 ile 4,294,967,295
unsigned short  sayi2 = 50;      // 0 ile 65,535
unsigned long   sayi3 = 1000;    // 0 ile 4,294,967,295+
```

### Tip Boyutlarını Öğrenme

```cpp
#include <iostream>
#include <limits>
using namespace std;

int main() {
    cout << "int boyutu: " << sizeof(int) << " byte" << endl;
    cout << "int max: " << numeric_limits<int>::max() << endl;
    cout << "int min: " << numeric_limits<int>::min() << endl;
    return 0;
}
```

### Auto Anahtar Kelimesi (C++11)

```cpp
auto sayi = 42;          // int
auto pi = 3.14;          // double
auto mesaj = "Merhaba";  // const char*
auto karakter = 'A';     // char
```

---

## Değişkenler ve Sabitler

### Değişken Tanımlama

```cpp
int yas = 25;
double maas = 5000.50;
char harf = 'A';
bool aktif = true;
string isim = "Ahmet";
```

### Sabitler

```cpp
// const ile sabit
const double PI = 3.14159;
const int MAX_BOYUT = 100;

// constexpr (derleme zamanı sabiti - C++11)
constexpr int BOYUT = 10;
constexpr double KARE(double x) { return x * x; }

// #define ile makro (önerilmez)
#define PI 3.14159
```

### Tip Dönüşümleri

```cpp
// Örtük (implicit) dönüşüm
int a = 10;
double b = a;  // int -> double otomatik

// Açık (explicit) dönüşüm
double x = 3.7;
int y = (int)x;              // C-style cast
int z = static_cast<int>(x); // C++ style cast (önerilen)

// Diğer cast türleri
// dynamic_cast    - Polimorfik tipler için
// const_cast      - const kaldırma/ekleme
// reinterpret_cast - Düşük seviye bit dönüşümü
```

---

## Operatörler

### Aritmetik Operatörler

```cpp
int a = 10, b = 3;

int toplam = a + b;    // 13
int fark = a - b;      // 7
int carpim = a * b;    // 30
int bolum = a / b;     // 3 (tam sayı bölme)
int kalan = a % b;     // 1 (mod)

double sonuc = (double)a / b;  // 3.333...
```

### Atama Operatörleri

```cpp
int x = 10;
x += 5;   // x = x + 5  -> 15
x -= 3;   // x = x - 3  -> 12
x *= 2;   // x = x * 2  -> 24
x /= 4;   // x = x / 4  -> 6
x %= 4;   // x = x % 4  -> 2
```

### Artırma/Azaltma Operatörleri

```cpp
int a = 5;
a++;      // Sonra artır: a = 6
++a;      // Önce artır: a = 7
a--;      // Sonra azalt: a = 6
--a;      // Önce azalt: a = 5

int b = a++;  // b = 5, a = 6
int c = ++a;  // c = 7, a = 7
```

### Karşılaştırma Operatörleri

```cpp
int a = 5, b = 10;

bool sonuc1 = (a == b);   // Eşit mi? false
bool sonuc2 = (a != b);   // Eşit değil mi? true
bool sonuc3 = (a < b);    // Küçük mü? true
bool sonuc4 = (a > b);    // Büyük mü? false
bool sonuc5 = (a <= b);   // Küçük eşit mi? true
bool sonuc6 = (a >= b);   // Büyük eşit mi? false

// Üç yollu karşılaştırma (C++20)
auto cmp = (a <=> b);     // -1, 0, veya 1 benzeri değer
```

### Mantıksal Operatörler

```cpp
bool x = true, y = false;

bool ve = x && y;      // AND: false
bool veya = x || y;    // OR: true
bool degil = !x;       // NOT: false
```

### Bit Operatörleri

```cpp
int a = 5;   // 0101 binary
int b = 3;   // 0011 binary

int ve = a & b;        // AND: 0001 = 1
int veya = a | b;      // OR:  0111 = 7
int xor_op = a ^ b;    // XOR: 0110 = 6
int degil = ~a;        // NOT: ...11111010
int sola = a << 1;     // Sola kaydır: 1010 = 10
int saga = a >> 1;     // Sağa kaydır: 0010 = 2
```

### Üçlü (Ternary) Operatör

```cpp
int a = 10, b = 20;
int max = (a > b) ? a : b;  // b = 20

string sonuc = (yas >= 18) ? "Yetişkin" : "Çocuk";
```

---

## Kontrol Yapıları

### if-else

```cpp
int not_degeri = 75;

if (not_degeri >= 90) {
    cout << "AA" << endl;
} else if (not_degeri >= 80) {
    cout << "BA" << endl;
} else if (not_degeri >= 70) {
    cout << "BB" << endl;
} else if (not_degeri >= 60) {
    cout << "CB" << endl;
} else {
    cout << "FF" << endl;
}
```

### if with Initializer (C++17)

```cpp
if (int x = hesapla(); x > 0) {
    cout << "Pozitif: " << x << endl;
}
// x burada kapsam dışı
```

### switch-case

```cpp
int gun = 3;

switch (gun) {
    case 1:
        cout << "Pazartesi" << endl;
        break;
    case 2:
        cout << "Salı" << endl;
        break;
    case 3:
        cout << "Çarşamba" << endl;
        break;
    case 4:
    case 5:
        cout << "Perşembe veya Cuma" << endl;
        break;
    default:
        cout << "Hafta sonu" << endl;
        break;
}
```

### switch with Initializer (C++17)

```cpp
switch (auto day = getDay(); day) {
    case 1: cout << "Pazartesi"; break;
    // ...
}
```

---

## Döngüler

### for Döngüsü

```cpp
// Klasik for
for (int i = 0; i < 10; i++) {
    cout << i << " ";
}

// Birden fazla değişken
for (int i = 0, j = 10; i < j; i++, j--) {
    cout << i << "-" << j << " ";
}

// Sonsuz döngü
for (;;) {
    // ...
    break; // Çıkış
}
```

### Range-based for (C++11)

```cpp
int dizi[] = {1, 2, 3, 4, 5};

// Değer ile
for (int x : dizi) {
    cout << x << " ";
}

// Referans ile (değiştirilebilir)
for (int& x : dizi) {
    x *= 2;
}

// const referans (performans için)
for (const int& x : dizi) {
    cout << x << " ";
}

// auto ile
for (auto& x : dizi) {
    cout << x << " ";
}
```

### while Döngüsü

```cpp
int sayac = 0;

while (sayac < 5) {
    cout << sayac << " ";
    sayac++;
}
```

### do-while Döngüsü

```cpp
int sayi;

do {
    cout << "Pozitif bir sayı girin: ";
    cin >> sayi;
} while (sayi <= 0);
```

### Döngü Kontrol İfadeleri

```cpp
// break - döngüden çık
for (int i = 0; i < 10; i++) {
    if (i == 5) break;
    cout << i << " ";  // 0 1 2 3 4
}

// continue - sonraki iterasyona geç
for (int i = 0; i < 10; i++) {
    if (i % 2 == 0) continue;
    cout << i << " ";  // 1 3 5 7 9
}

// goto (kullanımı önerilmez)
for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
        if (i * j > 25) goto cikis;
    }
}
cikis:
cout << "Döngülerden çıkıldı";
```

---

## Fonksiyonlar

### Temel Fonksiyon Yapısı

```cpp
// Fonksiyon bildirimi (prototip)
int topla(int a, int b);

// Fonksiyon tanımı
int topla(int a, int b) {
    return a + b;
}

// void fonksiyon
void selamla(string isim) {
    cout << "Merhaba " << isim << "!" << endl;
}

// Kullanım
int main() {
    int sonuc = topla(5, 3);
    selamla("Ahmet");
    return 0;
}
```

### Varsayılan Parametreler

```cpp
void yazdir(string mesaj, int tekrar = 1, char ayrac = '-') {
    for (int i = 0; i < tekrar; i++) {
        cout << mesaj << ayrac;
    }
    cout << endl;
}

// Kullanım
yazdir("Merhaba");           // tekrar=1, ayrac='-'
yazdir("Merhaba", 3);        // ayrac='-'
yazdir("Merhaba", 3, '*');
```

### Fonksiyon Aşırı Yükleme (Overloading)

```cpp
int topla(int a, int b) {
    return a + b;
}

double topla(double a, double b) {
    return a + b;
}

int topla(int a, int b, int c) {
    return a + b + c;
}

// Kullanım
topla(5, 3);        // int versiyonu
topla(2.5, 3.7);    // double versiyonu
topla(1, 2, 3);     // üç parametreli versiyon
```

### Inline Fonksiyonlar

```cpp
inline int kare(int x) {
    return x * x;
}

// constexpr fonksiyon (derleme zamanı)
constexpr int faktoriyel(int n) {
    return (n <= 1) ? 1 : n * faktoriyel(n - 1);
}
```

### Lambda İfadeleri (C++11)

```cpp
// Temel lambda
auto topla = [](int a, int b) { return a + b; };
cout << topla(3, 4) << endl;  // 7

// Capture listesi
int x = 10;
auto lambda1 = [x]() { return x * 2; };      // x'i değer ile yakala
auto lambda2 = [&x]() { x *= 2; };           // x'i referans ile yakala
auto lambda3 = [=]() { return x; };          // Tümünü değer ile
auto lambda4 = [&]() { x = 20; };            // Tümünü referans ile
auto lambda5 = [=, &x]() { x = 5; };         // x referans, diğerleri değer

// Dönüş tipi belirtme
auto lambda6 = [](int a, int b) -> double {
    return static_cast<double>(a) / b;
};

// Generic lambda (C++14)
auto generic = [](auto a, auto b) { return a + b; };
cout << generic(1, 2) << endl;       // 3
cout << generic(1.5, 2.5) << endl;   // 4.0
```

### Fonksiyon Pointer ve std::function

```cpp
#include <functional>

// Fonksiyon pointer
int (*fp)(int, int) = topla;
cout << fp(3, 4) << endl;

// std::function (daha esnek)
std::function<int(int, int)> func = topla;
func = [](int a, int b) { return a * b; };  // Lambda da atanabilir
```

### Özyineleme (Recursion)

```cpp
int faktoriyel(int n) {
    if (n <= 1) return 1;
    return n * faktoriyel(n - 1);
}

int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}
```

---

## Diziler ve Vektörler

### C-Style Diziler

```cpp
// Tanımlama
int sayilar[5];                        // Tanımsız değerler
int sayilar2[5] = {1, 2, 3, 4, 5};    // Başlatma
int sayilar3[] = {1, 2, 3};           // Boyut otomatik: 3
int sayilar4[5] = {1, 2};             // {1, 2, 0, 0, 0}
int sayilar5[5] = {};                 // Tümü 0

// Erişim
sayilar2[0] = 10;
cout << sayilar2[2] << endl;

// Boyut
int boyut = sizeof(sayilar2) / sizeof(sayilar2[0]);  // 5
```

### Çok Boyutlu Diziler

```cpp
// 2D dizi
int matris[3][4] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12}
};

// Erişim
cout << matris[1][2] << endl;  // 7

// Döngü ile gezinme
for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
        cout << matris[i][j] << " ";
    }
    cout << endl;
}
```

### std::array (C++11)

```cpp
#include <array>

std::array<int, 5> arr = {1, 2, 3, 4, 5};

cout << arr[0] << endl;          // 1
cout << arr.at(1) << endl;       // 2 (sınır kontrolü var)
cout << arr.size() << endl;      // 5
cout << arr.front() << endl;     // 1
cout << arr.back() << endl;      // 5

arr.fill(0);  // Tümünü 0 yap
```

### std::vector

```cpp
#include <vector>

// Tanımlama
vector<int> v1;                      // Boş vector
vector<int> v2(5);                   // 5 elemanlı, tümü 0
vector<int> v3(5, 10);               // 5 elemanlı, tümü 10
vector<int> v4 = {1, 2, 3, 4, 5};    // Başlatma listesi
vector<int> v5{1, 2, 3, 4, 5};       // Uniform initialization

// Eleman ekleme
v1.push_back(10);
v1.push_back(20);
v1.emplace_back(30);  // Daha verimli

// Eleman çıkarma
v1.pop_back();

// Erişim
cout << v4[0] << endl;        // Sınır kontrolü yok
cout << v4.at(1) << endl;     // Sınır kontrolü var
cout << v4.front() << endl;   // İlk eleman
cout << v4.back() << endl;    // Son eleman

// Boyut işlemleri
cout << v4.size() << endl;     // Eleman sayısı
cout << v4.capacity() << endl; // Kapasite
cout << v4.empty() << endl;    // Boş mu?

v4.resize(10);     // Boyutu değiştir
v4.reserve(100);   // Kapasite ayır
v4.shrink_to_fit(); // Kapasiteyi boyuta eşitle

// Temizleme
v4.clear();  // Tüm elemanları sil

// Ekleme ve silme
v4.insert(v4.begin() + 2, 100);  // 2. pozisyona ekle
v4.erase(v4.begin());            // İlk elemanı sil
v4.erase(v4.begin(), v4.begin() + 3);  // Aralık sil
```

---

## Pointerlar (İşaretçiler)

### Temel Pointer Kullanımı

```cpp
int sayi = 42;
int* ptr = &sayi;  // sayi'nin adresini al

cout << sayi << endl;    // 42 (değer)
cout << &sayi << endl;   // 0x... (adres)
cout << ptr << endl;     // 0x... (adres)
cout << *ptr << endl;    // 42 (dereferencing)

*ptr = 100;  // sayi artık 100
```

### Pointer Aritmetiği

```cpp
int dizi[] = {10, 20, 30, 40, 50};
int* ptr = dizi;  // İlk elemanın adresi

cout << *ptr << endl;      // 10
cout << *(ptr + 1) << endl; // 20
cout << *(ptr + 2) << endl; // 30

ptr++;  // Sonraki elemana git
cout << *ptr << endl;  // 20
```

### Pointer ve Diziler

```cpp
int dizi[] = {1, 2, 3, 4, 5};
int* ptr = dizi;

// İki yol da aynı
for (int i = 0; i < 5; i++) {
    cout << dizi[i] << " ";   // Dizi notasyonu
    cout << *(ptr + i) << " "; // Pointer aritmetiği
}
```

### Null Pointer

```cpp
int* ptr1 = nullptr;   // C++11 (önerilen)
int* ptr2 = NULL;      // C-style
int* ptr3 = 0;         // Eski yöntem

// Kontrol
if (ptr1 == nullptr) {
    cout << "Pointer null" << endl;
}

if (!ptr1) {
    cout << "Pointer null" << endl;
}
```

### Pointer to Pointer

```cpp
int sayi = 42;
int* ptr = &sayi;
int** pptr = &ptr;

cout << **pptr << endl;  // 42
```

### void Pointer

```cpp
int sayi = 42;
double ondalik = 3.14;

void* vptr;

vptr = &sayi;
cout << *(static_cast<int*>(vptr)) << endl;  // 42

vptr = &ondalik;
cout << *(static_cast<double*>(vptr)) << endl;  // 3.14
```

### const ile Pointer

```cpp
int x = 10, y = 20;

// Pointer to const (veri değiştirilemez)
const int* ptr1 = &x;
// *ptr1 = 30;  // HATA!
ptr1 = &y;     // OK

// Const pointer (adres değiştirilemez)
int* const ptr2 = &x;
*ptr2 = 30;    // OK
// ptr2 = &y;  // HATA!

// Const pointer to const (ikisi de değiştirilemez)
const int* const ptr3 = &x;
// *ptr3 = 30;  // HATA!
// ptr3 = &y;   // HATA!
```

### Fonksiyonlara Pointer Geçirme

```cpp
void degistir(int* ptr) {
    *ptr = 100;
}

void diziYazdir(int* dizi, int boyut) {
    for (int i = 0; i < boyut; i++) {
        cout << dizi[i] << " ";
    }
}

int main() {
    int sayi = 42;
    degistir(&sayi);
    cout << sayi << endl;  // 100

    int arr[] = {1, 2, 3, 4, 5};
    diziYazdir(arr, 5);
    return 0;
}
```

---

## Referanslar

### Temel Referans Kullanımı

```cpp
int sayi = 42;
int& ref = sayi;  // ref, sayi'nin takma adı

cout << sayi << endl;  // 42
cout << ref << endl;   // 42

ref = 100;
cout << sayi << endl;  // 100
```

### Referans vs Pointer

```cpp
int x = 10;

// Referans
int& ref = x;     // Başlatılmalı
ref = 20;         // x = 20

// Pointer
int* ptr = &x;    // nullptr olabilir
*ptr = 30;        // x = 30

// Farklar:
// - Referans başlatılmalı, pointer null olabilir
// - Referans yeniden atanamaz, pointer atanabilir
// - Referans için & operatörü gerekmez
```

### Fonksiyonlara Referans Geçirme

```cpp
// Değer ile (kopya)
void degerIle(int x) {
    x = 100;  // Orijinal etkilenmez
}

// Referans ile
void referansIle(int& x) {
    x = 100;  // Orijinal değişir
}

// const referans (sadece okuma)
void constRef(const int& x) {
    cout << x << endl;
    // x = 100;  // HATA!
}

// Büyük nesneler için const referans önerilir
void islemYap(const vector<int>& v) {
    // v üzerinde okuma işlemleri
}
```

### Referans Döndürme

```cpp
int& enBuyuk(int& a, int& b) {
    return (a > b) ? a : b;
}

int main() {
    int x = 10, y = 20;
    enBuyuk(x, y) = 100;  // y = 100
    return 0;
}
```

### Rvalue Referansları (C++11)

```cpp
int&& rref = 42;  // Rvalue referansı

// Move semantics için kullanılır
void fonk(string&& s) {
    // s'yi taşı (move)
}

string str = "Merhaba";
fonk(std::move(str));  // str artık geçersiz
```

---

## Stringler

### C-Style String

```cpp
char str1[] = "Merhaba";
char str2[20] = "Dünya";

// String fonksiyonları (cstring)
#include <cstring>

strlen(str1);              // Uzunluk: 7
strcpy(str2, str1);        // Kopyala
strcat(str1, str2);        // Birleştir
strcmp(str1, str2);        // Karşılaştır (0: eşit)
```

### std::string

```cpp
#include <string>

// Tanımlama
string s1;                    // Boş string
string s2 = "Merhaba";
string s3("Dünya");
string s4(5, 'a');           // "aaaaa"
string s5 = s2;              // Kopya

// Birleştirme
string s6 = s2 + " " + s3;   // "Merhaba Dünya"
s2 += " Dünya";

// Erişim
char c1 = s2[0];             // 'M'
char c2 = s2.at(1);          // 'e' (sınır kontrolü)
char c3 = s2.front();        // 'M'
char c4 = s2.back();         // Son karakter

// Uzunluk
int len1 = s2.length();
int len2 = s2.size();        // Aynı şey
bool bos = s2.empty();

// Alt string
string alt = s2.substr(0, 5);  // "Merha"

// Arama
size_t pos = s2.find("aba");   // 4 (bulunamazsa string::npos)
size_t pos2 = s2.rfind("a");   // Sondan ara

// Değiştirme
s2.replace(0, 3, "XXX");       // İlk 3 karakteri değiştir
s2.erase(0, 3);                // İlk 3 karakteri sil
s2.insert(0, "Ön ");           // Başa ekle

// Karşılaştırma
if (s2 == s3) { }
if (s2.compare(s3) == 0) { }

// Dönüşüm
const char* cstr = s2.c_str(); // C-string'e

// Sayısal dönüşümler
int sayi = stoi("123");
double d = stod("3.14");
string str = to_string(42);
```

### String Stream

```cpp
#include <sstream>

// Stringe yazma
stringstream ss;
ss << "Değer: " << 42 << " Pi: " << 3.14;
string sonuc = ss.str();

// Stringden okuma
string veri = "10 20 30";
stringstream ss2(veri);
int a, b, c;
ss2 >> a >> b >> c;  // a=10, b=20, c=30
```

---

## Yapılar (Struct)

### Temel Struct

```cpp
struct Nokta {
    double x;
    double y;
};

// Kullanım
Nokta p1;
p1.x = 3.0;
p1.y = 4.0;

Nokta p2 = {1.0, 2.0};        // Aggregate initialization
Nokta p3{5.0, 6.0};           // Uniform initialization
```

### Struct ile Fonksiyonlar

```cpp
struct Dikdortgen {
    double genislik;
    double yukseklik;

    // Üye fonksiyon
    double alan() {
        return genislik * yukseklik;
    }

    double cevre() {
        return 2 * (genislik + yukseklik);
    }
};

// Kullanım
Dikdortgen d = {10.0, 5.0};
cout << d.alan() << endl;   // 50
cout << d.cevre() << endl;  // 30
```

### Nested Struct

```cpp
struct Adres {
    string sehir;
    string sokak;
    int no;
};

struct Kisi {
    string isim;
    int yas;
    Adres adres;
};

// Kullanım
Kisi k = {"Ahmet", 25, {"İstanbul", "Atatürk Cad.", 42}};
cout << k.adres.sehir << endl;
```

---

## Sınıflar ve OOP

### Temel Sınıf Yapısı

```cpp
class Dikdortgen {
private:
    double genislik;
    double yukseklik;

public:
    // Constructor (yapıcı)
    Dikdortgen() : genislik(0), yukseklik(0) {}
    
    Dikdortgen(double g, double y) : genislik(g), yukseklik(y) {}

    // Getter
    double getGenislik() const { return genislik; }
    double getYukseklik() const { return yukseklik; }

    // Setter
    void setGenislik(double g) { genislik = g; }
    void setYukseklik(double y) { yukseklik = y; }

    // Üye fonksiyonlar
    double alan() const {
        return genislik * yukseklik;
    }

    double cevre() const {
        return 2 * (genislik + yukseklik);
    }
};

// Kullanım
Dikdortgen d1;
Dikdortgen d2(10.0, 5.0);
cout << d2.alan() << endl;  // 50
```

### Constructor Türleri

```cpp
class Kisi {
private:
    string isim;
    int yas;

public:
    // Varsayılan constructor
    Kisi() : isim(""), yas(0) {}

    // Parametreli constructor
    Kisi(string i, int y) : isim(i), yas(y) {}

    // Copy constructor
    Kisi(const Kisi& other) : isim(other.isim), yas(other.yas) {
        cout << "Copy constructor çağrıldı" << endl;
    }

    // Move constructor (C++11)
    Kisi(Kisi&& other) noexcept 
        : isim(std::move(other.isim)), yas(other.yas) {
        cout << "Move constructor çağrıldı" << endl;
    }

    // Destructor (yıkıcı)
    ~Kisi() {
        cout << "Destructor çağrıldı" << endl;
    }
};
```

### Operatör Aşırı Yükleme

```cpp
class Vektor2D {
public:
    double x, y;

    Vektor2D(double x = 0, double y = 0) : x(x), y(y) {}

    // + operatörü
    Vektor2D operator+(const Vektor2D& other) const {
        return Vektor2D(x + other.x, y + other.y);
    }

    // - operatörü
    Vektor2D operator-(const Vektor2D& other) const {
        return Vektor2D(x - other.x, y - other.y);
    }

    // * operatörü (skaler)
    Vektor2D operator*(double skaler) const {
        return Vektor2D(x * skaler, y * skaler);
    }

    // == operatörü
    bool operator==(const Vektor2D& other) const {
        return x == other.x && y == other.y;
    }

    // [] operatörü
    double& operator[](int index) {
        return (index == 0) ? x : y;
    }

    // << operatörü (friend)
    friend ostream& operator<<(ostream& os, const Vektor2D& v) {
        os << "(" << v.x << ", " << v.y << ")";
        return os;
    }
};

// Kullanım
Vektor2D v1(3, 4), v2(1, 2);
Vektor2D v3 = v1 + v2;    // (4, 6)
Vektor2D v4 = v1 * 2;     // (6, 8)
cout << v3 << endl;        // (4, 6)
```

### Static Üyeler

```cpp
class Sayac {
private:
    static int toplam;  // Static üye değişken
    int id;

public:
    Sayac() : id(++toplam) {}

    // Static üye fonksiyon
    static int getToplam() {
        return toplam;
    }

    int getId() const { return id; }
};

// Static üye tanımı (cpp dosyasında)
int Sayac::toplam = 0;

// Kullanım
Sayac s1, s2, s3;
cout << Sayac::getToplam() << endl;  // 3
```

### Friend Fonksiyon ve Sınıf

```cpp
class Kutu {
private:
    double uzunluk;

public:
    Kutu(double u) : uzunluk(u) {}

    // Friend fonksiyon
    friend void yazdir(const Kutu& k);

    // Friend sınıf
    friend class KutuYardimci;
};

void yazdir(const Kutu& k) {
    cout << k.uzunluk << endl;  // private üyeye erişebilir
}

class KutuYardimci {
public:
    void setUzunluk(Kutu& k, double u) {
        k.uzunluk = u;  // private üyeye erişebilir
    }
};
```

---

## Kalıtım (Inheritance)

### Temel Kalıtım

```cpp
// Temel sınıf (Base class)
class Hayvan {
protected:
    string isim;
    int yas;

public:
    Hayvan(string i, int y) : isim(i), yas(y) {}

    void bilgiGoster() {
        cout << "İsim: " << isim << ", Yaş: " << yas << endl;
    }

    virtual void sesCikar() {
        cout << "Hayvan sesi" << endl;
    }
};

// Türetilmiş sınıf (Derived class)
class Kopek : public Hayvan {
private:
    string cins;

public:
    Kopek(string i, int y, string c) : Hayvan(i, y), cins(c) {}

    void sesCikar() override {
        cout << "Hav hav!" << endl;
    }

    void oynaOyna() {
        cout << isim << " oynuyor!" << endl;
    }
};

// Kullanım
Kopek k("Karabaş", 3, "Golden");
k.bilgiGoster();
k.sesCikar();    // "Hav hav!"
k.oynaOyna();
```

### Kalıtım Türleri

```cpp
class A {
public:
    int x;
protected:
    int y;
private:
    int z;
};

// public kalıtım
class B : public A {
    // x public, y protected, z erişilemez
};

// protected kalıtım
class C : protected A {
    // x protected, y protected, z erişilemez
};

// private kalıtım
class D : private A {
    // x private, y private, z erişilemez
};
```

### Çoklu Kalıtım

```cpp
class Ucabilir {
public:
    virtual void uc() { cout << "Uçuyor" << endl; }
};

class Yuzebilir {
public:
    virtual void yuz() { cout << "Yüzüyor" << endl; }
};

class Ordek : public Ucabilir, public Yuzebilir {
public:
    void uc() override { cout << "Ördek uçuyor" << endl; }
    void yuz() override { cout << "Ördek yüzüyor" << endl; }
};
```

### Virtual Kalıtım (Diamond Problem)

```cpp
class A {
public:
    int deger;
};

class B : virtual public A {};
class C : virtual public A {};

class D : public B, public C {
    // Tek bir 'deger' kopyası var
};
```

---

## Polimorfizm

### Virtual Fonksiyonlar

```cpp
class Sekil {
public:
    virtual double alan() const = 0;  // Pure virtual (soyut)
    virtual double cevre() const = 0;
    virtual ~Sekil() {}               // Virtual destructor
};

class Daire : public Sekil {
private:
    double yaricap;

public:
    Daire(double r) : yaricap(r) {}

    double alan() const override {
        return 3.14159 * yaricap * yaricap;
    }

    double cevre() const override {
        return 2 * 3.14159 * yaricap;
    }
};

class Dikdortgen : public Sekil {
private:
    double genislik, yukseklik;

public:
    Dikdortgen(double g, double y) : genislik(g), yukseklik(y) {}

    double alan() const override {
        return genislik * yukseklik;
    }

    double cevre() const override {
        return 2 * (genislik + yukseklik);
    }
};

// Polimorfik kullanım
void sekilBilgisi(const Sekil& s) {
    cout << "Alan: " << s.alan() << endl;
    cout << "Çevre: " << s.cevre() << endl;
}

int main() {
    Daire d(5);
    Dikdortgen r(4, 6);

    sekilBilgisi(d);  // Daire metodları çağrılır
    sekilBilgisi(r);  // Dikdortgen metodları çağrılır

    // Pointer ile
    vector<Sekil*> sekiller;
    sekiller.push_back(new Daire(3));
    sekiller.push_back(new Dikdortgen(2, 4));

    for (Sekil* s : sekiller) {
        cout << s->alan() << endl;
        delete s;
    }

    return 0;
}
```

### dynamic_cast

```cpp
class Base {
public:
    virtual ~Base() {}
};

class Derived : public Base {
public:
    void ozelFonksiyon() {
        cout << "Derived'a özgü" << endl;
    }
};

void fonk(Base* ptr) {
    Derived* d = dynamic_cast<Derived*>(ptr);
    if (d != nullptr) {
        d->ozelFonksiyon();
    } else {
        cout << "Dönüşüm başarısız" << endl;
    }
}
```

---

## Şablonlar (Templates)

### Fonksiyon Şablonları

```cpp
template <typename T>
T maksimum(T a, T b) {
    return (a > b) ? a : b;
}

// Kullanım
cout << maksimum(10, 20) << endl;       // int
cout << maksimum(3.14, 2.71) << endl;   // double
cout << maksimum('a', 'z') << endl;     // char

// Açık tip belirtme
cout << maksimum<int>(10, 20) << endl;
```

### Birden Fazla Template Parametresi

```cpp
template <typename T, typename U>
auto topla(T a, U b) -> decltype(a + b) {
    return a + b;
}

// C++14 ile daha basit
template <typename T, typename U>
auto topla2(T a, U b) {
    return a + b;
}
```

### Sınıf Şablonları

```cpp
template <typename T>
class Kutu {
private:
    T icerik;

public:
    Kutu(T i) : icerik(i) {}

    T getIcerik() const { return icerik; }
    void setIcerik(T i) { icerik = i; }
};

// Kullanım
Kutu<int> kutu1(42);
Kutu<string> kutu2("Merhaba");
Kutu<double> kutu3(3.14);

cout << kutu1.getIcerik() << endl;
cout << kutu2.getIcerik() << endl;
```

### Template Specialization

```cpp
// Genel şablon
template <typename T>
class Yazici {
public:
    void yazdir(T deger) {
        cout << "Genel: " << deger << endl;
    }
};

// string için özelleştirilmiş
template <>
class Yazici<string> {
public:
    void yazdir(string deger) {
        cout << "String: \"" << deger << "\"" << endl;
    }
};
```

### Variadic Templates (C++11)

```cpp
// Base case
void yazdir() {
    cout << endl;
}

// Recursive template
template <typename T, typename... Args>
void yazdir(T ilk, Args... geri) {
    cout << ilk << " ";
    yazdir(geri...);
}

// Kullanım
yazdir(1, 2.5, "merhaba", 'a');  // 1 2.5 merhaba a
```

---

## İstisna Yönetimi (Exception Handling)

### try-catch Blokları

```cpp
try {
    int sonuc = bolme(10, 0);
} catch (const runtime_error& e) {
    cout << "Hata: " << e.what() << endl;
} catch (const exception& e) {
    cout << "Genel hata: " << e.what() << endl;
} catch (...) {
    cout << "Bilinmeyen hata" << endl;
}
```

### throw İfadesi

```cpp
double bolme(double a, double b) {
    if (b == 0) {
        throw runtime_error("Sıfıra bölme hatası!");
    }
    return a / b;
}

int kontrolluErisim(vector<int>& v, int index) {
    if (index < 0 || index >= v.size()) {
        throw out_of_range("Index sınır dışı: " + to_string(index));
    }
    return v[index];
}
```

### Standart İstisna Sınıfları

```cpp
#include <stdexcept>

// exception           - Temel sınıf
// logic_error         - Mantık hataları
//   - invalid_argument
//   - domain_error
//   - length_error
//   - out_of_range
// runtime_error       - Çalışma zamanı hataları
//   - range_error
//   - overflow_error
//   - underflow_error
```

### Özel İstisna Sınıfı

```cpp
class OzelHata : public exception {
private:
    string mesaj;
    int kod;

public:
    OzelHata(const string& msg, int k) : mesaj(msg), kod(k) {}

    const char* what() const noexcept override {
        return mesaj.c_str();
    }

    int getKod() const { return kod; }
};

// Kullanım
try {
    throw OzelHata("Kritik hata oluştu", 500);
} catch (const OzelHata& e) {
    cout << "Hata " << e.getKod() << ": " << e.what() << endl;
}
```

### noexcept Belirteci

```cpp
void guvenlifonk() noexcept {
    // Bu fonksiyon istisna fırlatmaz
}

void belkiFirlatir() noexcept(false) {
    // İstisna fırlatabilir
}
```

---

## Dosya İşlemleri

### Dosyaya Yazma

```cpp
#include <fstream>

// ofstream ile yazma
ofstream dosya("veri.txt");

if (dosya.is_open()) {
    dosya << "Merhaba Dünya!" << endl;
    dosya << "Satır 2" << endl;
    dosya << 42 << " " << 3.14 << endl;
    dosya.close();
}

// Ekleme modu
ofstream dosya2("veri.txt", ios::app);
dosya2 << "Yeni satır" << endl;
dosya2.close();
```

### Dosyadan Okuma

```cpp
#include <fstream>
#include <string>

// ifstream ile okuma
ifstream dosya("veri.txt");

if (dosya.is_open()) {
    string satir;
    
    // Satır satır okuma
    while (getline(dosya, satir)) {
        cout << satir << endl;
    }
    dosya.close();
}

// Kelime kelime okuma
ifstream dosya2("veri.txt");
string kelime;
while (dosya2 >> kelime) {
    cout << kelime << endl;
}

// Karakter karakter okuma
ifstream dosya3("veri.txt");
char c;
while (dosya3.get(c)) {
    cout << c;
}
```

### Binary Dosya İşlemleri

```cpp
#include <fstream>

struct Kayit {
    int id;
    char isim[50];
    double maas;
};

// Binary yazma
ofstream dosya("veri.bin", ios::binary);
Kayit k = {1, "Ahmet", 5000.0};
dosya.write(reinterpret_cast<char*>(&k), sizeof(Kayit));
dosya.close();

// Binary okuma
ifstream dosya2("veri.bin", ios::binary);
Kayit k2;
dosya2.read(reinterpret_cast<char*>(&k2), sizeof(Kayit));
cout << k2.id << " " << k2.isim << " " << k2.maas << endl;
dosya2.close();
```

### Dosya Konumu

```cpp
fstream dosya("veri.txt", ios::in | ios::out);

// Konum öğrenme
streampos pozisyon = dosya.tellg();  // Okuma pozisyonu
streampos pozisyon2 = dosya.tellp(); // Yazma pozisyonu

// Konum değiştirme
dosya.seekg(0, ios::beg);  // Başa git
dosya.seekg(0, ios::end);  // Sona git
dosya.seekg(10, ios::cur); // 10 byte ileri
dosya.seekg(-5, ios::cur); // 5 byte geri
```

---

## STL (Standard Template Library)

### Konteynerler

#### vector

```cpp
#include <vector>

vector<int> v = {1, 2, 3, 4, 5};

v.push_back(6);
v.pop_back();
v.insert(v.begin() + 2, 10);
v.erase(v.begin());

for (int x : v) cout << x << " ";
```

#### list

```cpp
#include <list>

list<int> lst = {1, 2, 3, 4, 5};

lst.push_front(0);
lst.push_back(6);
lst.pop_front();
lst.pop_back();
lst.remove(3);  // Değer ile sil
lst.sort();
lst.reverse();
lst.unique();   // Ardışık tekrarları sil
```

#### deque

```cpp
#include <deque>

deque<int> dq = {2, 3, 4};

dq.push_front(1);
dq.push_back(5);
dq.pop_front();
dq.pop_back();
cout << dq[1] << endl;  // Random access
```

#### set / multiset

```cpp
#include <set>

set<int> s = {3, 1, 4, 1, 5};  // {1, 3, 4, 5} - tekrarlar yok

s.insert(2);
s.erase(3);
auto it = s.find(4);
if (it != s.end()) cout << *it << endl;

// multiset - tekrarlara izin verir
multiset<int> ms = {1, 1, 2, 2, 3};
cout << ms.count(1) << endl;  // 2
```

#### map / multimap

```cpp
#include <map>

map<string, int> m;
m["elma"] = 5;
m["armut"] = 3;
m.insert({"muz", 7});

cout << m["elma"] << endl;  // 5

for (auto& [anahtar, deger] : m) {  // C++17
    cout << anahtar << ": " << deger << endl;
}

// Arama
if (m.find("elma") != m.end()) {
    cout << "Bulundu" << endl;
}

if (m.count("armut") > 0) {
    cout << "Var" << endl;
}
```

#### unordered_set / unordered_map

```cpp
#include <unordered_set>
#include <unordered_map>

// Hash tabanlı, O(1) ortalama erişim
unordered_set<int> us = {1, 2, 3};
unordered_map<string, int> um = {{"a", 1}, {"b", 2}};
```

#### stack

```cpp
#include <stack>

stack<int> st;
st.push(1);
st.push(2);
st.push(3);

cout << st.top() << endl;  // 3
st.pop();
cout << st.size() << endl; // 2
cout << st.empty() << endl; // false
```

#### queue

```cpp
#include <queue>

queue<int> q;
q.push(1);
q.push(2);
q.push(3);

cout << q.front() << endl;  // 1
cout << q.back() << endl;   // 3
q.pop();
```

#### priority_queue

```cpp
#include <queue>

// Max-heap (varsayılan)
priority_queue<int> pq;
pq.push(3);
pq.push(1);
pq.push(4);
cout << pq.top() << endl;  // 4

// Min-heap
priority_queue<int, vector<int>, greater<int>> minPq;
minPq.push(3);
minPq.push(1);
minPq.push(4);
cout << minPq.top() << endl;  // 1
```

### Algoritmalar

```cpp
#include <algorithm>
#include <numeric>

vector<int> v = {5, 2, 8, 1, 9, 3};

// Sıralama
sort(v.begin(), v.end());                    // Artan
sort(v.begin(), v.end(), greater<int>());    // Azalan
sort(v.begin(), v.end(), [](int a, int b) {  // Özel
    return a > b;
});

// Arama
auto it = find(v.begin(), v.end(), 5);
bool var = binary_search(v.begin(), v.end(), 5);  // Sıralı için

// Min/Max
auto minIt = min_element(v.begin(), v.end());
auto maxIt = max_element(v.begin(), v.end());
auto [minE, maxE] = minmax_element(v.begin(), v.end());

// Sayma
int adet = count(v.begin(), v.end(), 5);
int adet2 = count_if(v.begin(), v.end(), [](int x) { return x > 3; });

// Dönüştürme
transform(v.begin(), v.end(), v.begin(), [](int x) { return x * 2; });

// Toplam
int toplam = accumulate(v.begin(), v.end(), 0);

// Ters çevirme
reverse(v.begin(), v.end());

// Karıştırma
random_shuffle(v.begin(), v.end());  // Deprecated
shuffle(v.begin(), v.end(), default_random_engine{});

// Kopyalama
vector<int> v2(v.size());
copy(v.begin(), v.end(), v2.begin());

// Silme (erase-remove idiom)
v.erase(remove(v.begin(), v.end(), 5), v.end());

// Unique (sıralı olmalı)
v.erase(unique(v.begin(), v.end()), v.end());

// for_each
for_each(v.begin(), v.end(), [](int x) { cout << x << " "; });

// all_of, any_of, none_of
bool hepsi = all_of(v.begin(), v.end(), [](int x) { return x > 0; });
bool birisi = any_of(v.begin(), v.end(), [](int x) { return x > 5; });
bool hicbiri = none_of(v.begin(), v.end(), [](int x) { return x < 0; });
```

### Iteratorlar

```cpp
vector<int> v = {1, 2, 3, 4, 5};

// Normal iterator
for (vector<int>::iterator it = v.begin(); it != v.end(); ++it) {
    cout << *it << " ";
}

// auto ile
for (auto it = v.begin(); it != v.end(); ++it) {
    cout << *it << " ";
}

// Reverse iterator
for (auto rit = v.rbegin(); rit != v.rend(); ++rit) {
    cout << *rit << " ";
}

// Const iterator
for (auto cit = v.cbegin(); cit != v.cend(); ++cit) {
    cout << *cit << " ";
}
```

---

## Bellek Yönetimi

### new ve delete

```cpp
// Tek değişken
int* ptr = new int;
*ptr = 42;
delete ptr;

// Başlangıç değeri ile
int* ptr2 = new int(100);
delete ptr2;

// Dizi
int* arr = new int[10];
arr[0] = 1;
delete[] arr;  // Dizi için delete[]

// 2D dizi
int** matris = new int*[3];
for (int i = 0; i < 3; i++) {
    matris[i] = new int[4];
}
// Silme
for (int i = 0; i < 3; i++) {
    delete[] matris[i];
}
delete[] matris;
```

### Smart Pointerlar (C++11)

#### unique_ptr

```cpp
#include <memory>

// Oluşturma
unique_ptr<int> p1 = make_unique<int>(42);  // C++14
unique_ptr<int> p2(new int(42));            // C++11

cout << *p1 << endl;  // 42

// Sahiplik aktarma (kopyalanamaz)
unique_ptr<int> p3 = std::move(p1);
// p1 artık nullptr

// Dizi için
unique_ptr<int[]> arr = make_unique<int[]>(10);
arr[0] = 1;

// Raw pointer alma
int* raw = p2.get();

// Sahipliği bırakma
int* released = p2.release();
delete released;

// Yenisiyle değiştirme
p3.reset(new int(100));
```

#### shared_ptr

```cpp
#include <memory>

// Oluşturma
shared_ptr<int> p1 = make_shared<int>(42);
shared_ptr<int> p2 = p1;  // Paylaşımlı sahiplik

cout << p1.use_count() << endl;  // 2

// p1 veya p2 scope dışına çıkınca sayaç azalır
// Sayaç 0 olunca bellek serbest bırakılır
```

#### weak_ptr

```cpp
#include <memory>

shared_ptr<int> sp = make_shared<int>(42);
weak_ptr<int> wp = sp;  // Sayacı artırmaz

// Kullanım için shared_ptr'a dönüştür
if (auto locked = wp.lock()) {
    cout << *locked << endl;
}

// Geçerliliği kontrol
if (!wp.expired()) {
    auto sp2 = wp.lock();
}
```

### Circular Reference Problemi

```cpp
struct Dugum {
    shared_ptr<Dugum> sonraki;
    weak_ptr<Dugum> onceki;  // weak_ptr ile döngüyü kır
};
```

---

## Önişlemci Direktifleri

### #define

```cpp
#define PI 3.14159
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define KARE(x) ((x) * (x))
#define DEBUG_LOG(msg) cout << "DEBUG: " << msg << endl
```

### Koşullu Derleme

```cpp
#define DEBUG

#ifdef DEBUG
    cout << "Debug modu" << endl;
#endif

#ifndef RELEASE
    cout << "Release değil" << endl;
#endif

#if defined(DEBUG) && !defined(RELEASE)
    // Debug ama Release değil
#endif

#if VERSION >= 2
    // Versiyon 2 ve üstü
#elif VERSION == 1
    // Versiyon 1
#else
    // Diğer
#endif
```

### Header Guard

```cpp
// myheader.h
#ifndef MYHEADER_H
#define MYHEADER_H

// Header içeriği

#endif

// Veya modern yöntem
#pragma once
```

### Diğer Direktifler

```cpp
#include <iostream>     // Sistem header
#include "myheader.h"   // Kullanıcı header

#pragma once            // Header guard alternatifi
#pragma pack(1)         // Struct packing

#error "Derleme hatası mesajı"
#warning "Uyarı mesajı"

__FILE__    // Dosya adı
__LINE__    // Satır numarası
__DATE__    // Derleme tarihi
__TIME__    // Derleme zamanı
__func__    // Fonksiyon adı
```

---

## Modern C++ Özellikleri

### C++11

```cpp
// Auto
auto x = 42;
auto it = v.begin();

// Range-based for
for (auto& elem : container) { }

// Lambda
auto f = [](int x) { return x * 2; };

// nullptr
int* ptr = nullptr;

// Uniform initialization
vector<int> v{1, 2, 3};

// Move semantics
string s2 = std::move(s1);

// Smart pointers
unique_ptr<int> up;
shared_ptr<int> sp;

// constexpr
constexpr int kare(int x) { return x * x; }

// override / final
void f() override;
void g() final;

// enum class
enum class Renk { Kirmizi, Yesil, Mavi };

// initializer_list
void f(initializer_list<int> list);

// Variadic templates
template<typename... Args>
void f(Args... args);

// static_assert
static_assert(sizeof(int) == 4, "int 4 byte olmalı");

// Thread support
#include <thread>
#include <mutex>
```

### C++14

```cpp
// Generic lambda
auto f = [](auto x, auto y) { return x + y; };

// Return type deduction
auto f() { return 42; }

// make_unique
auto ptr = make_unique<int>(42);

// Binary literals
int b = 0b1010;

// Digit separators
int big = 1'000'000;

// [[deprecated]]
[[deprecated("Yeni fonksiyon kullan")]]
void eskiFonksiyon();
```

### C++17

```cpp
// Structured bindings
auto [x, y] = make_pair(1, 2);
auto [a, b, c] = make_tuple(1, 2, 3);
for (auto& [key, value] : map) { }

// if with initializer
if (auto it = m.find(key); it != m.end()) { }

// std::optional
optional<int> getValue();
if (auto val = getValue()) { }

// std::variant
variant<int, string, double> v;
v = 42;
v = "hello";

// std::any
any a = 42;
a = "hello"s;

// Fold expressions
template<typename... Args>
auto sum(Args... args) {
    return (... + args);
}

// [[nodiscard]]
[[nodiscard]] int calculate();

// Inline variables
inline int global_var = 42;

// constexpr if
template<typename T>
void f(T t) {
    if constexpr (is_integral_v<T>) {
        // T integral ise
    } else {
        // Değilse
    }
}

// std::filesystem
#include <filesystem>
namespace fs = std::filesystem;
```

### C++20

```cpp
// Concepts
template<typename T>
concept Integral = is_integral_v<T>;

template<Integral T>
T topla(T a, T b) { return a + b; }

// Ranges
#include <ranges>
auto result = v | views::filter([](int x) { return x > 0; })
                | views::transform([](int x) { return x * 2; });

// Coroutines
#include <coroutine>

// Three-way comparison (Spaceship operator)
auto operator<=>(const MyClass& other) const = default;

// Modules
export module mymodule;
import mymodule;

// consteval
consteval int f() { return 42; }  // Derleme zamanında hesaplanmalı

// constinit
constinit int x = 42;

// [[likely]] / [[unlikely]]
if (x > 0) [[likely]] { }

// std::span
void f(span<int> arr);

// std::format
string s = format("Değer: {}", 42);

// Designated initializers
struct Point { int x, y; };
Point p = {.x = 1, .y = 2};
```

---

## İyi Pratikler

### Genel Kurallar

1. **RAII (Resource Acquisition Is Initialization)** kullanın
2. **Smart pointer** tercih edin, raw pointer'dan kaçının
3. **const** mümkün olduğunca kullanın
4. **Referans** ile parametre geçin (büyük nesneler için)
5. **Range-based for** tercih edin
6. **auto** kullanın ama okunabilirliği koruyun
7. **nullptr** kullanın, NULL veya 0 değil
8. **enum class** kullanın, düz enum değil
9. **override** ve **final** belirteçlerini kullanın
10. **[[nodiscard]]** önemli dönüş değerleri için

### Kod Örneği

```cpp
#include <iostream>
#include <memory>
#include <vector>
#include <string>

// Modern C++ örneği
class Ogrenci {
private:
    std::string isim;
    int numara;
    std::vector<double> notlar;

public:
    // Constructor
    Ogrenci(std::string i, int n) 
        : isim(std::move(i)), numara(n) {}

    // Getter (const)
    [[nodiscard]] const std::string& getIsim() const { return isim; }
    [[nodiscard]] int getNumara() const { return numara; }

    // Not ekleme
    void notEkle(double not_degeri) {
        notlar.push_back(not_degeri);
    }

    // Ortalama hesaplama
    [[nodiscard]] double ortalama() const {
        if (notlar.empty()) return 0.0;
        
        double toplam = 0.0;
        for (const auto& n : notlar) {
            toplam += n;
        }
        return toplam / static_cast<double>(notlar.size());
    }
};

int main() {
    // Smart pointer kullanımı
    auto ogrenci = std::make_unique<Ogrenci>("Ahmet", 12345);
    
    ogrenci->notEkle(85.5);
    ogrenci->notEkle(90.0);
    ogrenci->notEkle(78.5);

    std::cout << ogrenci->getIsim() << " - Ortalama: " 
              << ogrenci->ortalama() << std::endl;

    return 0;
}
```

### Derleme Bayrakları

```bash
# Uyarıları aç
g++ -Wall -Wextra -Werror -pedantic program.cpp

# Optimizasyon
g++ -O2 program.cpp       # Normal optimizasyon
g++ -O3 program.cpp       # Agresif optimizasyon
g++ -Og program.cpp       # Debug için optimizasyon

# Debug bilgisi
g++ -g program.cpp

# Standart belirtme
g++ -std=c++17 program.cpp
g++ -std=c++20 program.cpp

# Address Sanitizer (hata ayıklama)
g++ -fsanitize=address -g program.cpp
```

---

## Kaynaklar

- [cppreference.com](https://en.cppreference.com/)
- [cplusplus.com](https://cplusplus.com/)
- [isocpp.org](https://isocpp.org/)
- [LearnCpp.com](https://www.learncpp.com/)

---

### İleri Konular

Öğretebileceğim İleri Konular

1. Veri Yapıları ve Algoritmalar

Linked list, stack, queue implementasyonu

Binary tree, heap, graph yapıları

Sıralama algoritmaları (quicksort, mergesort)

Arama algoritmaları (BFS, DFS, A*)

Dynamic programming

Big O analizi

2. Çoklu İş Parçacığı (Multithreading)

std::thread, std::async

Mutex, lock_guard, unique_lock

Condition variables

Atomic operasyonlar

Thread pool implementasyonu

Race condition ve deadlock önleme

3. Ağ Programlama (Network)

Socket programlama (TCP/UDP)

Client-server mimarisi

HTTP istemci/sunucu

Asenkron I/O (Boost.Asio)

5. Veritabanı Entegrasyonu

SQLite ile çalışma

MySQL/PostgreSQL bağlantısı

ORM kavramları

6. Tasarım Desenleri (Design Patterns)

Singleton, Factory, Builder

Observer, Strategy, Command

Adapter, Decorator, Proxy

MVC, MVVM mimarileri

7. Modern C++ Derinlemesine

Move semantics detaylı

Perfect forwarding

SFINAE ve type traits

Concepts (C++20)

Coroutines (C++20)

Ranges (C++20)

Modules (C++20)

8. Düşük Seviye / Sistem Programlama

İşletim sistemi kavramları

Bellek yönetimi detaylı

Cache optimizasyonu

SIMD programlama

Inline assembly

9. Embedded / Gömülü Sistemler

Mikrodenetleyici programlama

Bare-metal C++

RTOS kavramları

Donanım arayüzleri

10. Test ve Kalite

Test Driven Development (TDD)

Mocking detaylı

Fuzzing

Code coverage

Static analysis araçları