#pragma once

// OpenSSL Temel Include'lar
#include <openssl/aes.h>        // Simetrik şifreleme (AES)
#include <openssl/rsa.h>        // Asimetrik şifreleme (RSA)
#include <openssl/pem.h>        // PEM format okuma/yazma
#include <openssl/sha.h>        // Hash fonksiyonları (SHA256)
#include <openssl/hmac.h>       // HMAC (mesaj doğrulama)
#include <openssl/evp.h>        // Yüksek seviye şifreleme API
#include <openssl/bio.h>        // I/O abstraction
#include <openssl/buffer.h>     // Buffer yönetimi
#include <openssl/rand.h>       // Güvenli rastgele sayı
#include <openssl/err.h>        // Hata yönetimi

#include <string>
#include <vector>

namespace openssl_usage {

    // 1. Simetrik Şifreleme (AES-256-CBC)
    std::string aes_encrypt(const std::string& plaintext, const std::string& key);
    std::string aes_decrypt(const std::string& ciphertext, const std::string& key);

    // 2. Asimetrik Şifreleme (RSA)
    void rsa_example();

    // 3. Hash Fonksiyonları (SHA256)
    std::string sha256_hash(const std::string& input);

    // 4. HMAC (Mesaj Doğrulama Kodu)
    std::string hmac_sha256(const std::string& message, const std::string& key);

    // 5. Base64 Encoding/Decoding
    std::string base64_encode(const std::vector<unsigned char>& input);
    std::vector<unsigned char> base64_decode(const std::string& input);

    // 6. Güvenli Rastgele Sayı Üretimi
    std::vector<unsigned char> generate_random_bytes(int length);

    // 7. Dijital İmza (RSA)
    void digital_signature_example();

    // Tüm özellikleri gösteren demo fonksiyonu
    void run_all_examples();
}
/*
   SSL/TLS İletişimi
 
  - HTTPS sunucu/istemci bağlantıları
  - Güvenli soket iletişimi
  - TLS 1.2/1.3 protokolleri
  - SSL handshake ve sertifika doğrulama

  Sertifika Yönetimi

  - X.509 sertifika oluşturma
  - Certificate Signing Request (CSR) oluşturma
  - Sertifika imzalama (CA işlemleri)
  - Sertifika doğrulama ve zincir kontrolü
  - PEM/DER format dönüşümleri
  - CRL (Certificate Revocation List) işlemleri

  Farklı Şifreleme Algoritmaları

  - Simetrik: DES, 3DES, Blowfish, ChaCha20, Camellia
  - Asimetrik: DSA, Elliptic Curve (ECC), Ed25519
  - Akış şifreleri: RC4, ChaCha20-Poly1305
  - Farklı modlar: ECB, CFB, OFB, GCM, CTR

  Hash ve Özet Fonksiyonları

  - MD5, SHA1, SHA384, SHA512
  - BLAKE2, RIPEMD160
  - Whirlpool

  Gelişmiş Kriptografi

  - Elliptic Curve Cryptography (ECC)
    - ECDSA (dijital imza)
    - ECDH (anahtar değişimi)
    - Farklı eğriler (secp256k1, P-256, P-384)
  - Diffie-Hellman anahtar değişimi
  - Key Derivation Functions
    - PBKDF2 (parola tabanlı)
    - HKDF
    - scrypt, Argon2 (bcrypt)

  Veri Bütünlüğü ve Doğrulama

  - Message Authentication Codes (MAC)
  - Authenticated Encryption (GCM, CCM)
  - CMAC, GMAC

  Rastgele Sayı Üretimi

  - CSPRNG (Cryptographically Secure)
  - Seed yönetimi
  - Entropy toplama

  PEM/DER İşlemleri

  - Anahtar okuma/yazma (PEM, DER)
  - Sertifika format dönüşümleri
  - Password-protected key'ler

  PKCS Standartları

  - PKCS#7 (CMS - Cryptographic Message Syntax)
  - PKCS#8 (Private Key Info)
  - PKCS#12 (.pfx dosyaları)

  BIO (Binary I/O)

  - Memory BIO
  - File BIO
  - Socket BIO
  - SSL BIO
  - Base64 BIO filter
*/