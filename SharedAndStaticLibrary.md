# Cpp Eğitim notları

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