#include "openssl_usage.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstring>

namespace openssl_usage {

    // ============================================
    // 1. SİMETRİK ŞİFRELEME (AES-256-CBC)
    // ============================================
    std::string aes_encrypt(const std::string& plaintext, const std::string& key) {
        // AES için 256-bit anahtar ve IV oluştur
        unsigned char aes_key[32], iv[16];
        memset(aes_key, 0, 32);
        memset(iv, 0, 16);
        memcpy(aes_key, key.c_str(), std::min(key.length(), size_t(32)));

        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        if (!ctx) return "";

        EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, aes_key, iv);

        int max_output_len = plaintext.length() + AES_BLOCK_SIZE;
        std::vector<unsigned char> ciphertext(max_output_len);
        int len = 0, ciphertext_len = 0;

        EVP_EncryptUpdate(ctx, ciphertext.data(), &len,
            reinterpret_cast<const unsigned char*>(plaintext.c_str()), plaintext.length());
        ciphertext_len = len;

        EVP_EncryptFinal_ex(ctx, ciphertext.data() + len, &len);
        ciphertext_len += len;
        EVP_CIPHER_CTX_free(ctx);

        // Binary data'yı Base64'e çevir (güvenli saklama için)
        ciphertext.resize(ciphertext_len);
        return base64_encode(ciphertext);
    }

    std::string aes_decrypt(const std::string& ciphertext_b64, const std::string& key) {
        // Base64'ten binary'ye çevir
        std::vector<unsigned char> ciphertext = base64_decode(ciphertext_b64);

        // Aynı anahtar ve IV ile deşifreleme
        unsigned char aes_key[32], iv[16];
        memset(aes_key, 0, 32);
        memset(iv, 0, 16);
        memcpy(aes_key, key.c_str(), std::min(key.length(), size_t(32)));

        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        if (!ctx) return "";

        EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, aes_key, iv);

        std::vector<unsigned char> plaintext(ciphertext.size() + AES_BLOCK_SIZE);
        int len = 0, plaintext_len = 0;

        EVP_DecryptUpdate(ctx, plaintext.data(), &len,
            ciphertext.data(), ciphertext.size());
        plaintext_len = len;

        EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &len);
        plaintext_len += len;
        EVP_CIPHER_CTX_free(ctx);

        return std::string(plaintext.begin(), plaintext.begin() + plaintext_len);
    }

    // ============================================
    // 2. ASİMETRİK ŞİFRELEME (RSA)
    // ============================================
    void rsa_example() {
        std::cout << "\n=== RSA Örneği ===\n";

        // RSA anahtar çifti oluştur (2048 bit)
        EVP_PKEY* pkey = EVP_PKEY_new();
        EVP_PKEY_CTX* ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_RSA, nullptr);

        EVP_PKEY_keygen_init(ctx);
        EVP_PKEY_CTX_set_rsa_keygen_bits(ctx, 2048);
        EVP_PKEY_keygen(ctx, &pkey);

        std::cout << "RSA 2048-bit anahtar çifti oluşturuldu\n";

        // Basit şifreleme örneği
        const char* message = "Gizli mesaj";
        size_t message_len = strlen(message);

        // Buffer boyutunu hesapla
        EVP_PKEY_CTX* enc_ctx = EVP_PKEY_CTX_new(pkey, nullptr);
        EVP_PKEY_encrypt_init(enc_ctx);
        EVP_PKEY_CTX_set_rsa_padding(enc_ctx, RSA_PKCS1_OAEP_PADDING);

        // Gerekli buffer boyutunu öğren
        size_t encrypted_len = 0;
        EVP_PKEY_encrypt(enc_ctx, nullptr, &encrypted_len,
            reinterpret_cast<const unsigned char*>(message), message_len);

        std::vector<unsigned char> encrypted(encrypted_len);
        EVP_PKEY_encrypt(enc_ctx, encrypted.data(), &encrypted_len,
            reinterpret_cast<const unsigned char*>(message), message_len);

        std::cout << "Mesaj RSA ile şifrelendi (şifreli boyut: " << encrypted_len << " byte)\n";

        // Deşifreleme
        EVP_PKEY_CTX* dec_ctx = EVP_PKEY_CTX_new(pkey, nullptr);
        EVP_PKEY_decrypt_init(dec_ctx);
        EVP_PKEY_CTX_set_rsa_padding(dec_ctx, RSA_PKCS1_OAEP_PADDING);

        size_t decrypted_len = 0;
        EVP_PKEY_decrypt(dec_ctx, nullptr, &decrypted_len, encrypted.data(), encrypted_len);

        std::vector<unsigned char> decrypted(decrypted_len + 1);
        EVP_PKEY_decrypt(dec_ctx, decrypted.data(), &decrypted_len, encrypted.data(), encrypted_len);
        decrypted[decrypted_len] = '\0';

        std::cout << "Deşifreli mesaj: " << decrypted.data() << "\n";

        EVP_PKEY_CTX_free(enc_ctx);
        EVP_PKEY_CTX_free(dec_ctx);
        EVP_PKEY_CTX_free(ctx);
        EVP_PKEY_free(pkey);
    }

    // ============================================
    // 3. HASH FONKSİYONLARI (SHA256)
    // ============================================
    std::string sha256_hash(const std::string& input) {
        unsigned char hash[SHA256_DIGEST_LENGTH];
        SHA256(reinterpret_cast<const unsigned char*>(input.c_str()),
               input.length(), hash);

        // Hash'i hex string'e çevir
        std::stringstream ss;
        for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
            ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
        }
        return ss.str();
    }

    // ============================================
    // 4. HMAC (Mesaj Doğrulama Kodu)
    // ============================================
    std::string hmac_sha256(const std::string& message, const std::string& key) {
        unsigned char digest[EVP_MAX_MD_SIZE];
        unsigned int digest_len = 0;

        // HMAC-SHA256 hesapla
        HMAC(EVP_sha256(),
             key.c_str(), key.length(),
             reinterpret_cast<const unsigned char*>(message.c_str()),
             message.length(),
             digest, &digest_len);

        // Hex string'e çevir
        std::stringstream ss;
        for(unsigned int i = 0; i < digest_len; i++) {
            ss << std::hex << std::setw(2) << std::setfill('0') << (int)digest[i];
        }
        return ss.str();
    }

    // ============================================
    // 5. BASE64 ENCODING/DECODING
    // ============================================
    std::string base64_encode(const std::vector<unsigned char>& input) {
        BIO* bio = BIO_new(BIO_s_mem());
        BIO* b64 = BIO_new(BIO_f_base64());
        bio = BIO_push(b64, bio);

        BIO_set_flags(bio, BIO_FLAGS_BASE64_NO_NL); // Tek satır
        BIO_write(bio, input.data(), input.size());
        BIO_flush(bio);

        BUF_MEM* buffer;
        BIO_get_mem_ptr(bio, &buffer);
        std::string result(buffer->data, buffer->length);

        BIO_free_all(bio);
        return result;
    }

    std::vector<unsigned char> base64_decode(const std::string& input) {
        BIO* bio = BIO_new_mem_buf(input.data(), input.length());
        BIO* b64 = BIO_new(BIO_f_base64());
        bio = BIO_push(b64, bio);

        BIO_set_flags(bio, BIO_FLAGS_BASE64_NO_NL);

        std::vector<unsigned char> result(input.length());
        int decoded_len = BIO_read(bio, result.data(), input.length());
        result.resize(decoded_len);

        BIO_free_all(bio);
        return result;
    }

    // ============================================
    // 6. GÜVENLİ RASTGELE SAYI ÜRETİMİ
    // ============================================
    std::vector<unsigned char> generate_random_bytes(int length) {
        std::vector<unsigned char> buffer(length);
        // Kriptografik olarak güvenli rastgele sayı üret
        RAND_bytes(buffer.data(), length);
        return buffer;
    }

    // ============================================
    // 7. DİJİTAL İMZA (RSA)
    // ============================================
    void digital_signature_example() {
        std::cout << "\n=== Dijital İmza Örneği ===\n";

        // Anahtar çifti oluştur
        EVP_PKEY* pkey = EVP_PKEY_new();
        EVP_PKEY_CTX* pkey_ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_RSA, nullptr);
        EVP_PKEY_keygen_init(pkey_ctx);
        EVP_PKEY_CTX_set_rsa_keygen_bits(pkey_ctx, 2048);
        EVP_PKEY_keygen(pkey_ctx, &pkey);
        EVP_PKEY_CTX_free(pkey_ctx);

        const char* message = "Bu mesaj dijital olarak imzalanmıştır";

        // İmza oluştur
        EVP_MD_CTX* sign_ctx = EVP_MD_CTX_new();
        EVP_SignInit(sign_ctx, EVP_sha256());
        EVP_SignUpdate(sign_ctx, message, strlen(message));

        std::vector<unsigned char> signature(EVP_PKEY_size(pkey));
        unsigned int signature_len = 0;
        EVP_SignFinal(sign_ctx, signature.data(), &signature_len, pkey);

        std::cout << "Mesaj imzalandı (imza boyutu: " << signature_len << " byte)\n";

        // İmzayı doğrula
        EVP_MD_CTX* verify_ctx = EVP_MD_CTX_new();
        EVP_VerifyInit(verify_ctx, EVP_sha256());
        EVP_VerifyUpdate(verify_ctx, message, strlen(message));

        int verify_result = EVP_VerifyFinal(verify_ctx, signature.data(), signature_len, pkey);

        if(verify_result == 1) {
            std::cout << "İmza doğrulandı: Geçerli ✓\n";
        } else {
            std::cout << "İmza doğrulanamadı: Geçersiz ✗\n";
        }

        EVP_MD_CTX_free(sign_ctx);
        EVP_MD_CTX_free(verify_ctx);
        EVP_PKEY_free(pkey);
    }

    // ============================================
    // TÜM ÖZELLİKLERİ GÖSTEREN DEMO
    // ============================================
    void run_all_examples() {
        std::cout << "\n╔════════════════════════════════════════╗\n";
        std::cout << "║   OpenSSL Tüm Özellikler Demo         ║\n";
        std::cout << "╚════════════════════════════════════════╝\n";

        // 1. AES Şifreleme
        std::cout << "\n1. AES-256 Simetrik Şifreleme:\n";
        std::string plaintext = "Merhaba OpenSSL!";
        std::string key = "gizli-anahtar-2024";

        std::string encrypted = aes_encrypt(plaintext, key);
        std::cout << "   Orijinal: " << plaintext << "\n";
        std::cout << "   Şifreli (Base64): " << encrypted << "\n";

        std::string decrypted = aes_decrypt(encrypted, key);
        std::cout << "   Deşifreli: " << decrypted << "\n";

        // 2. RSA
        rsa_example();

        // 3. SHA256 Hash
        std::cout << "\n=== SHA256 Hash ===\n";
        std::string text = "OpenSSL hash örneği";
        std::string hash = sha256_hash(text);
        std::cout << "Metin: " << text << "\n";
        std::cout << "SHA256: " << hash << "\n";

        // 4. HMAC
        std::cout << "\n=== HMAC-SHA256 ===\n";
        std::string msg = "Doğrulanacak mesaj";
        std::string hmac_key = "secret-key";
        std::string hmac = hmac_sha256(msg, hmac_key);
        std::cout << "Mesaj: " << msg << "\n";
        std::cout << "HMAC: " << hmac << "\n";

        // 5. Base64
        std::cout << "\n=== Base64 Encoding ===\n";
        std::vector<unsigned char> data = {'O', 'p', 'e', 'n', 'S', 'S', 'L'};
        std::string encoded = base64_encode(data);
        std::cout << "Orijinal: OpenSSL\n";
        std::cout << "Base64: " << encoded << "\n";

        std::vector<unsigned char> decoded = base64_decode(encoded);
        std::cout << "Decoded: " << std::string(decoded.begin(), decoded.end()) << "\n";

        // 6. Random
        std::cout << "\n=== Güvenli Rastgele Sayı ===\n";
        auto random_bytes = generate_random_bytes(16);
        std::cout << "16 rastgele byte (hex): ";
        for(auto b : random_bytes) {
            std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)b;
        }
        std::cout << std::dec << "\n";

        // 7. Dijital İmza
        digital_signature_example();

        std::cout << "\n╔════════════════════════════════════════╗\n";
        std::cout << "║   Tüm örnekler tamamlandı!            ║\n";
        std::cout << "╚════════════════════════════════════════╝\n\n";
    }
}
