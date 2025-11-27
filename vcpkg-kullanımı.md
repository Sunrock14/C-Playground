# Vcpkg ile c++ 

## Vcpkg Genel iþlemler
Ýlk olarak github üstünden Vcpkg deposunu klonla
```bash
git clone https://github.com/microsoft/vcpkg.git
```
Belgelerim veya benzer silinmeyecek bir dizine klonlayalým.
Daha sonra klonladýðýnýz dizine git:

```bash
cd vcpkg
.\vckg 
.\bootstrap-vcpkg.bat
```
vcpkg'i visual studio ile kullanmak için aþaðýdaki komutu çalýþtýrýn:

```bash
.\vcpkg integrate install
```
Bunu yaptýðýmýzda vcpkg ile yüklediðimiz kütüphaneler otomatik olarak visual studio projelerimize dahil edebiliriz.

```c++
#include "zlib.h"
#include "fmt/core.h"
#include "sqlite3.h"
```

```bash
vcpks search <kütüphane-ismi>
```


Ardýndan vcpkg kullanarak kütüphane yükleyebilirsiniz.
```bash
.\vcpkg install zlib
.\vcpkg install fmt
.\vcpkg install sqlite3
.\vcpkg install boost
.\vcpkg install openssl
```

## Asýl Þokomelli kýsým burasý
Diyelim ki bir proje oluþturduk ve bu projede vcpkg ile kütüphanelerr kullanmak istiyoruz.
Paketleri global yüklemek yerine proje içerisine çekebiliyoruz.

Aþaðýdaki adýmlarý takip et.

Eðer komut ile kullanýlan kütüphaneleri projeye eklemek istiyosak ilk olarak 
```bash
vcpkg new --application --name <proje-ismi>
```
Sonrasýnda kütüphane eklemek için
```bash
vcpkg add port <kütüphane-ismi>
example:
vcpkg add port fmt
vcpkg add port zlib
```

Sonrasýnda 
```bash
vcpkg install
```
```bash
vcpkg export --zip --output-dir E:\Path\CodeLocation
```
Bu yapýlan kütüphanenin dll ve lib dosyalarýný proje içerisine çekiyor. Fakat daha derli toplu bir yapý için düzenlemek gerekebilir.