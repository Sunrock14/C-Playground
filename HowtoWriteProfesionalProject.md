# Profesyonel C++ Projesi Nasıl Yazılır?

## İçindekiler

1. [Proje Yapısı](#1-proje-yapısı)
2. [Build Sistemi (CMake)](#2-build-sistemi-cmake)
3. [Kodlama Standartları](#3-kodlama-standartları)
4. [Header ve Source Dosya Organizasyonu](#4-header-ve-source-dosya-organizasyonu)
5. [Namespace Kullanımı](#5-namespace-kullanımı)
6. [Hata Yönetimi](#6-hata-yönetimi)
7. [Bellek Yönetimi](#7-bellek-yönetimi)
8. [Test Yazımı](#8-test-yazımı)
9. [Dokümantasyon](#9-dokümantasyon)
10. [Versiyon Kontrolü (Git)](#10-versiyon-kontrolü-git)
11. [Bağımlılık Yönetimi](#11-bağımlılık-yönetimi)
12. [CI/CD Pipeline](#12-cicd-pipeline)
13. [Performans ve Optimizasyon](#13-performans-ve-optimizasyon)
14. [Güvenlik](#14-güvenlik)
15. [Örnek Proje](#15-örnek-proje)

---

## 1. Proje Yapısı

### Standart Dizin Yapısı

```
MyProject/
├── CMakeLists.txt              # Ana CMake dosyası
├── README.md                   # Proje açıklaması
├── LICENSE                     # Lisans dosyası
├── .gitignore                  # Git ignore dosyası
├── .clang-format               # Kod formatlama kuralları
├── .clang-tidy                 # Statik analiz kuralları
│
├── cmake/                      # CMake modülleri
│   ├── CompilerWarnings.cmake
│   ├── Sanitizers.cmake
│   └── FindXXX.cmake
│
├── include/                    # Public header dosyaları
│   └── myproject/
│       ├── core/
│       │   ├── types.hpp
│       │   └── config.hpp
│       ├── utils/
│       │   └── logger.hpp
│       └── myproject.hpp       # Ana header
│
├── src/                        # Kaynak dosyaları
│   ├── CMakeLists.txt
│   ├── core/
│   │   ├── types.cpp
│   │   └── config.cpp
│   ├── utils/
│   │   └── logger.cpp
│   └── main.cpp
│
├── tests/                      # Test dosyaları
│   ├── CMakeLists.txt
│   ├── unit/
│   │   ├── test_types.cpp
│   │   └── test_logger.cpp
│   └── integration/
│       └── test_system.cpp
│
├── examples/                   # Örnek kodlar
│   ├── CMakeLists.txt
│   └── basic_usage.cpp
│
├── docs/                       # Dokümantasyon
│   ├── Doxyfile
│   └── api/
│
├── third_party/                # Üçüncü parti kütüphaneler
│   └── ...
│
├── scripts/                    # Yardımcı scriptler
│   ├── build.sh
│   ├── format.sh
│   └── run_tests.sh
│
└── build/                      # Build çıktıları (gitignore'da)
    └── ...
```

### Alternatif Yapı (Küçük Projeler)

```
SmallProject/
├── CMakeLists.txt
├── README.md
├── include/
│   └── project.hpp
├── src/
│   ├── project.cpp
│   └── main.cpp
└── tests/
    └── test_project.cpp
```

---

## 2. Build Sistemi (CMake)

### Ana CMakeLists.txt

```cmake
# Minimum CMake versiyonu
cmake_minimum_required(VERSION 3.16)

# Proje tanımı
project(MyProject
    VERSION 1.0.0
    DESCRIPTION "Profesyonel C++ Projesi"
    LANGUAGES CXX
)

# C++ standardı
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build tipi varsayılanı
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Seçenekler
option(MYPROJECT_BUILD_TESTS "Build tests" ON)
option(MYPROJECT_BUILD_EXAMPLES "Build examples" ON)
option(MYPROJECT_BUILD_DOCS "Build documentation" OFF)
option(MYPROJECT_ENABLE_COVERAGE "Enable coverage reporting" OFF)
option(MYPROJECT_ENABLE_SANITIZERS "Enable sanitizers" OFF)

# CMake modüllerini ekle
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Compiler uyarıları
include(CompilerWarnings)

# Sanitizers (opsiyonel)
if(MYPROJECT_ENABLE_SANITIZERS)
    include(Sanitizers)
endif()

# Bağımlılıkları bul
find_package(Threads REQUIRED)
# find_package(fmt REQUIRED)
# find_package(spdlog REQUIRED)

# Include dizinleri
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Alt dizinleri ekle
add_subdirectory(src)

# Testler
if(MYPROJECT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Örnekler
if(MYPROJECT_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Dokümantasyon
if(MYPROJECT_BUILD_DOCS)
    add_subdirectory(docs)
endif()

# Install kuralları
install(
    DIRECTORY include/
    DESTINATION include
)

# Package config
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/MyProjectConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
```

### src/CMakeLists.txt

```cmake
# Kaynak dosyaları
set(SOURCES
    core/types.cpp
    core/config.cpp
    utils/logger.cpp
)

# Statik veya paylaşımlı kütüphane
add_library(myproject_lib ${SOURCES})

# Hedef özellikleri
target_include_directories(myproject_lib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Bağımlılıklar
target_link_libraries(myproject_lib
    PUBLIC
        Threads::Threads
    PRIVATE
        # fmt::fmt
)

# Compiler özellikleri
target_compile_features(myproject_lib PUBLIC cxx_std_17)

# Ana çalıştırılabilir
add_executable(myproject main.cpp)
target_link_libraries(myproject PRIVATE myproject_lib)

# Install
install(TARGETS myproject_lib myproject
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)
```

### cmake/CompilerWarnings.cmake

```cmake
# Compiler uyarıları
function(set_project_warnings target)
    set(MSVC_WARNINGS
        /W4
        /WX
        /permissive-
    )

    set(CLANG_WARNINGS
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wconversion
        -Wsign-conversion
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
        -Wimplicit-fallthrough
    )

    set(GCC_WARNINGS
        ${CLANG_WARNINGS}
        -Wmisleading-indentation
        -Wduplicated-cond
        -Wduplicated-branches
        -Wlogical-op
        -Wuseless-cast
    )

    if(MSVC)
        set(WARNINGS ${MSVC_WARNINGS})
    elseif(CMAKE_CXX_COMPILER_ID MATCHES ".*Clang")
        set(WARNINGS ${CLANG_WARNINGS})
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        set(WARNINGS ${GCC_WARNINGS})
    endif()

    target_compile_options(${target} PRIVATE ${WARNINGS})
endfunction()
```

### cmake/Sanitizers.cmake

```cmake
# Sanitizer desteği
function(enable_sanitizers target)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES ".*Clang")
        set(SANITIZERS "")

        option(ENABLE_SANITIZER_ADDRESS "Enable address sanitizer" ON)
        if(ENABLE_SANITIZER_ADDRESS)
            list(APPEND SANITIZERS "address")
        endif()

        option(ENABLE_SANITIZER_UNDEFINED "Enable undefined behavior sanitizer" ON)
        if(ENABLE_SANITIZER_UNDEFINED)
            list(APPEND SANITIZERS "undefined")
        endif()

        option(ENABLE_SANITIZER_THREAD "Enable thread sanitizer" OFF)
        if(ENABLE_SANITIZER_THREAD)
            list(APPEND SANITIZERS "thread")
        endif()

        list(JOIN SANITIZERS "," LIST_OF_SANITIZERS)

        if(LIST_OF_SANITIZERS)
            target_compile_options(${target} PRIVATE -fsanitize=${LIST_OF_SANITIZERS})
            target_link_options(${target} PRIVATE -fsanitize=${LIST_OF_SANITIZERS})
        endif()
    endif()
endfunction()
```

### Build Komutları

```bash
# Build dizini oluştur
mkdir build && cd build

# CMake yapılandır
cmake .. -DCMAKE_BUILD_TYPE=Release

# Debug build
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Testlerle birlikte
cmake .. -DMYPROJECT_BUILD_TESTS=ON

# Derle
cmake --build . --config Release -j$(nproc)

# Install
cmake --install . --prefix /usr/local

# Testleri çalıştır
ctest --output-on-failure
```

---

## 3. Kodlama Standartları

### .clang-format

```yaml
---
Language: Cpp
BasedOnStyle: Google

# Genel ayarlar
IndentWidth: 4
TabWidth: 4
UseTab: Never
ColumnLimit: 100

# Hizalama
AlignAfterOpenBracket: Align
AlignConsecutiveAssignments: true
AlignConsecutiveDeclarations: false
AlignOperands: true
AlignTrailingComments: true

# Parantezler
BreakBeforeBraces: Attach
Cpp11BracedListStyle: true

# Include sıralama
SortIncludes: true
IncludeBlocks: Regroup
IncludeCategories:
  - Regex: '^<.*\.h>'
    Priority: 1
  - Regex: '^<.*>'
    Priority: 2
  - Regex: '^".*"'
    Priority: 3

# Boşluklar
SpaceAfterCStyleCast: false
SpaceAfterTemplateKeyword: true
SpaceBeforeAssignmentOperators: true
SpaceBeforeParens: ControlStatements
SpacesInAngles: false
SpacesInContainerLiterals: false
SpacesInParentheses: false

# Pointer/Reference hizalama
DerivePointerAlignment: false
PointerAlignment: Left

# Diğer
AllowShortBlocksOnASingleLine: Empty
AllowShortFunctionsOnASingleLine: Inline
AllowShortIfStatementsOnASingleLine: Never
AllowShortLoopsOnASingleLine: false
BreakConstructorInitializers: BeforeColon
ConstructorInitializerAllOnOneLineOrOnePerLine: true
FixNamespaceComments: true
NamespaceIndentation: None
ReflowComments: true
```

### .clang-tidy

```yaml
---
Checks: >
  -*,
  bugprone-*,
  cert-*,
  clang-analyzer-*,
  cppcoreguidelines-*,
  google-*,
  hicpp-*,
  misc-*,
  modernize-*,
  performance-*,
  portability-*,
  readability-*,
  -modernize-use-trailing-return-type,
  -readability-magic-numbers,
  -cppcoreguidelines-avoid-magic-numbers

WarningsAsErrors: ''

HeaderFilterRegex: '.*'

CheckOptions:
  - key: readability-identifier-naming.ClassCase
    value: CamelCase
  - key: readability-identifier-naming.FunctionCase
    value: camelBack
  - key: readability-identifier-naming.VariableCase
    value: lower_case
  - key: readability-identifier-naming.ConstantCase
    value: UPPER_CASE
  - key: readability-identifier-naming.PrivateMemberSuffix
    value: '_'
  - key: cppcoreguidelines-special-member-functions.AllowSoleDefaultDtor
    value: true
```

### İsimlendirme Kuralları

```cpp
// Sınıflar ve Structlar: PascalCase
class UserManager;
struct ConfigData;

// Fonksiyonlar: camelCase veya snake_case
void processData();
void process_data();

// Değişkenler: camelCase veya snake_case
int userCount;
int user_count;

// Sabitler: UPPER_SNAKE_CASE
const int MAX_BUFFER_SIZE = 1024;
constexpr double PI = 3.14159;

// Private üyeler: trailing underscore
class MyClass {
private:
    int value_;
    std::string name_;
};

// Namespace: lowercase
namespace myproject {
namespace utils {
}
}

// Template parametreleri: PascalCase
template <typename ValueType, typename Allocator>

// Enum: PascalCase
enum class Color {
    Red,
    Green,
    Blue
};

// Makrolar (kaçının): UPPER_SNAKE_CASE
#define MYPROJECT_VERSION_MAJOR 1
```

---

## 4. Header ve Source Dosya Organizasyonu

### Header Dosyası Şablonu

```cpp
// include/myproject/utils/logger.hpp

#pragma once  // veya include guard

// Sistem headerleri
#include <memory>
#include <string>
#include <string_view>

// Proje headerleri
#include "myproject/core/types.hpp"

// Forward declarations
namespace myproject {
class Config;
}

namespace myproject::utils {

/**
 * @brief Log seviyelerini tanımlar
 */
enum class LogLevel {
    Trace,
    Debug,
    Info,
    Warning,
    Error,
    Fatal
};

/**
 * @brief Thread-safe logger sınıfı
 * 
 * @details Bu sınıf singleton pattern kullanır ve
 * birden fazla output hedefine yazabilir.
 * 
 * @example
 * @code
 * auto& logger = Logger::instance();
 * logger.info("Mesaj: {}", value);
 * @endcode
 */
class Logger {
public:
    // Singleton erişimi
    static Logger& instance();

    // Kopyalama/taşıma yok
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

    // Log metodları
    void setLevel(LogLevel level);
    [[nodiscard]] LogLevel getLevel() const noexcept;

    void trace(std::string_view message);
    void debug(std::string_view message);
    void info(std::string_view message);
    void warning(std::string_view message);
    void error(std::string_view message);
    void fatal(std::string_view message);

    // Template log metodu
    template <typename... Args>
    void log(LogLevel level, std::string_view format, Args&&... args);

private:
    Logger();
    ~Logger();

    class Impl;
    std::unique_ptr<Impl> impl_;
};

// Inline/template implementasyonları
template <typename... Args>
void Logger::log(LogLevel level, std::string_view format, Args&&... args) {
    // İmplementasyon...
}

}  // namespace myproject::utils
```

### Source Dosyası Şablonu

```cpp
// src/utils/logger.cpp

#include "myproject/utils/logger.hpp"

// Sistem headerleri
#include <chrono>
#include <iostream>
#include <mutex>
#include <sstream>

// Private/internal headerler
#include "internal/format_utils.hpp"

namespace myproject::utils {

// Pimpl implementasyonu
class Logger::Impl {
public:
    Impl() : level_(LogLevel::Info) {}

    void write(LogLevel level, std::string_view message) {
        std::lock_guard<std::mutex> lock(mutex_);
        
        if (level < level_) return;

        auto now = std::chrono::system_clock::now();
        std::cout << "[" << formatTime(now) << "] "
                  << "[" << levelToString(level) << "] "
                  << message << "\n";
    }

    LogLevel level_;
    std::mutex mutex_;

private:
    static std::string levelToString(LogLevel level) {
        switch (level) {
            case LogLevel::Trace:   return "TRACE";
            case LogLevel::Debug:   return "DEBUG";
            case LogLevel::Info:    return "INFO";
            case LogLevel::Warning: return "WARN";
            case LogLevel::Error:   return "ERROR";
            case LogLevel::Fatal:   return "FATAL";
        }
        return "UNKNOWN";
    }

    static std::string formatTime(
        const std::chrono::system_clock::time_point& tp
    ) {
        // Zaman formatlama...
        return "2024-01-01 12:00:00";
    }
};

// Singleton instance
Logger& Logger::instance() {
    static Logger instance;
    return instance;
}

// Constructor/Destructor
Logger::Logger() : impl_(std::make_unique<Impl>()) {}
Logger::~Logger() = default;

// Metodlar
void Logger::setLevel(LogLevel level) {
    impl_->level_ = level;
}

LogLevel Logger::getLevel() const noexcept {
    return impl_->level_;
}

void Logger::trace(std::string_view message) {
    impl_->write(LogLevel::Trace, message);
}

void Logger::debug(std::string_view message) {
    impl_->write(LogLevel::Debug, message);
}

void Logger::info(std::string_view message) {
    impl_->write(LogLevel::Info, message);
}

void Logger::warning(std::string_view message) {
    impl_->write(LogLevel::Warning, message);
}

void Logger::error(std::string_view message) {
    impl_->write(LogLevel::Error, message);
}

void Logger::fatal(std::string_view message) {
    impl_->write(LogLevel::Fatal, message);
}

}  // namespace myproject::utils
```

### Include Sıralaması

```cpp
// 1. İlgili header (source için)
#include "myproject/myclass.hpp"

// 2. C sistem headerleri
#include <cstddef>
#include <cstring>

// 3. C++ standart kütüphane
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

// 4. Üçüncü parti kütüphaneler
#include <fmt/format.h>
#include <spdlog/spdlog.h>

// 5. Proje headerleri
#include "myproject/core/config.hpp"
#include "myproject/utils/helpers.hpp"

// 6. Platform-spesifik (koşullu)
#ifdef _WIN32
#include <windows.h>
#elif __linux__
#include <unistd.h>
#endif
```

---

## 5. Namespace Kullanımı

### Namespace Yapısı

```cpp
// Ana namespace
namespace myproject {

// Alt namespaceler
namespace core {
    class Engine;
    class Config;
}

namespace utils {
    class Logger;
    class Timer;
}

namespace io {
    class FileReader;
    class FileWriter;
}

// Detay/internal namespace
namespace detail {
    // İç implementasyon, dışarıdan kullanılmamalı
    void internalFunction();
}

}  // namespace myproject

// Kullanım
myproject::core::Engine engine;
myproject::utils::Logger::instance().info("Mesaj");
```

### Nested Namespace (C++17)

```cpp
// C++17 öncesi
namespace myproject {
namespace core {
namespace impl {
    class Helper {};
}
}
}

// C++17 ve sonrası
namespace myproject::core::impl {
    class Helper {};
}
```

### Anonymous Namespace

```cpp
// source.cpp
namespace {
    // Bu dosyaya özel (internal linkage)
    constexpr int INTERNAL_CONSTANT = 42;
    
    void helperFunction() {
        // Sadece bu dosyadan erişilebilir
    }
}

// static yerine tercih edin
// static void oldStyle() {}  // Eski yöntem
```

### Inline Namespace (Versiyonlama)

```cpp
namespace myproject {

inline namespace v2 {
    class Api {
        // Versiyon 2 implementasyonu
    };
}

namespace v1 {
    class Api {
        // Eski versiyon
    };
}

}  // namespace myproject

// Kullanım
myproject::Api api;       // v2::Api kullanır
myproject::v1::Api old;   // Eski versiyonu açıkça kullan
```

---

## 6. Hata Yönetimi

### Exception Sınıfları

```cpp
// include/myproject/core/exceptions.hpp
#pragma once

#include <exception>
#include <string>
#include <string_view>

namespace myproject {

/**
 * @brief Proje için temel exception sınıfı
 */
class Exception : public std::exception {
public:
    explicit Exception(std::string message)
        : message_(std::move(message)) {}

    [[nodiscard]] const char* what() const noexcept override {
        return message_.c_str();
    }

protected:
    std::string message_;
};

/**
 * @brief Dosya işlem hataları
 */
class FileException : public Exception {
public:
    FileException(std::string_view filename, std::string_view operation)
        : Exception(buildMessage(filename, operation))
        , filename_(filename) {}

    [[nodiscard]] const std::string& filename() const noexcept {
        return filename_;
    }

private:
    static std::string buildMessage(std::string_view filename, 
                                    std::string_view operation) {
        return std::string("File operation '") + std::string(operation) 
               + "' failed for: " + std::string(filename);
    }

    std::string filename_;
};

/**
 * @brief Geçersiz argüman hatası
 */
class InvalidArgumentException : public Exception {
public:
    explicit InvalidArgumentException(std::string_view argument)
        : Exception(std::string("Invalid argument: ") + std::string(argument)) {}
};

/**
 * @brief Kaynak bulunamadı hatası
 */
class NotFoundException : public Exception {
public:
    explicit NotFoundException(std::string_view resource)
        : Exception(std::string("Resource not found: ") + std::string(resource)) {}
};

}  // namespace myproject
```

### Exception Kullanımı

```cpp
#include "myproject/core/exceptions.hpp"
#include <fstream>

namespace myproject::io {

class FileReader {
public:
    explicit FileReader(const std::string& path) : path_(path) {
        stream_.open(path);
        if (!stream_.is_open()) {
            throw FileException(path, "open");
        }
    }

    std::string readAll() {
        if (!stream_.good()) {
            throw FileException(path_, "read");
        }

        std::stringstream buffer;
        buffer << stream_.rdbuf();
        return buffer.str();
    }

private:
    std::string path_;
    std::ifstream stream_;
};

}  // namespace myproject::io

// Kullanım
void processFile(const std::string& path) {
    try {
        myproject::io::FileReader reader(path);
        auto content = reader.readAll();
        // İşle...
    } catch (const myproject::FileException& e) {
        std::cerr << "File error: " << e.what() << "\n";
        std::cerr << "Filename: " << e.filename() << "\n";
    } catch (const myproject::Exception& e) {
        std::cerr << "Project error: " << e.what() << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Standard error: " << e.what() << "\n";
    }
}
```

### std::expected (C++23) / Result Pattern

```cpp
// C++23 öncesi için basit Result tipi
#include <variant>
#include <string>

namespace myproject {

template <typename T, typename E = std::string>
class Result {
public:
    // Başarı durumu
    static Result ok(T value) {
        return Result(std::move(value));
    }

    // Hata durumu
    static Result error(E err) {
        return Result(std::move(err), false);
    }

    [[nodiscard]] bool isOk() const noexcept {
        return std::holds_alternative<T>(data_);
    }

    [[nodiscard]] bool isError() const noexcept {
        return std::holds_alternative<E>(data_);
    }

    [[nodiscard]] const T& value() const {
        return std::get<T>(data_);
    }

    [[nodiscard]] T& value() {
        return std::get<T>(data_);
    }

    [[nodiscard]] const E& error() const {
        return std::get<E>(data_);
    }

    // Operator overloads
    explicit operator bool() const noexcept {
        return isOk();
    }

private:
    explicit Result(T value) : data_(std::move(value)) {}
    Result(E error, bool) : data_(std::move(error)) {}

    std::variant<T, E> data_;
};

// Kullanım
Result<int, std::string> divide(int a, int b) {
    if (b == 0) {
        return Result<int, std::string>::error("Division by zero");
    }
    return Result<int, std::string>::ok(a / b);
}

void example() {
    auto result = divide(10, 2);
    if (result) {
        std::cout << "Result: " << result.value() << "\n";
    } else {
        std::cout << "Error: " << result.error() << "\n";
    }
}

}  // namespace myproject
```

### Error Codes

```cpp
#include <system_error>

namespace myproject {

enum class ErrorCode {
    Success = 0,
    FileNotFound,
    PermissionDenied,
    InvalidFormat,
    NetworkError,
    Timeout
};

class ErrorCategory : public std::error_category {
public:
    [[nodiscard]] const char* name() const noexcept override {
        return "myproject";
    }

    [[nodiscard]] std::string message(int ev) const override {
        switch (static_cast<ErrorCode>(ev)) {
            case ErrorCode::Success:
                return "Success";
            case ErrorCode::FileNotFound:
                return "File not found";
            case ErrorCode::PermissionDenied:
                return "Permission denied";
            case ErrorCode::InvalidFormat:
                return "Invalid format";
            case ErrorCode::NetworkError:
                return "Network error";
            case ErrorCode::Timeout:
                return "Operation timed out";
            default:
                return "Unknown error";
        }
    }
};

inline const std::error_category& errorCategory() {
    static ErrorCategory instance;
    return instance;
}

inline std::error_code make_error_code(ErrorCode e) {
    return {static_cast<int>(e), errorCategory()};
}

}  // namespace myproject

// std::error_code ile entegrasyon
namespace std {
template <>
struct is_error_code_enum<myproject::ErrorCode> : true_type {};
}
```

---

## 7. Bellek Yönetimi

### Smart Pointer Kullanımı

```cpp
#include <memory>

namespace myproject {

class Resource {
public:
    Resource() { std::cout << "Resource created\n"; }
    ~Resource() { std::cout << "Resource destroyed\n"; }
    void use() { std::cout << "Resource used\n"; }
};

// unique_ptr - Tek sahiplik
class UniqueOwner {
public:
    UniqueOwner() : resource_(std::make_unique<Resource>()) {}

    // Sahipliği transfer et
    std::unique_ptr<Resource> release() {
        return std::move(resource_);
    }

    // Erişim
    Resource* get() { return resource_.get(); }
    Resource& operator*() { return *resource_; }
    Resource* operator->() { return resource_.get(); }

private:
    std::unique_ptr<Resource> resource_;
};

// shared_ptr - Paylaşımlı sahiplik
class SharedResource {
public:
    static std::shared_ptr<SharedResource> create() {
        return std::make_shared<SharedResource>();
    }

    void doWork() {
        // İş yap
    }
};

// weak_ptr - Döngüsel referansları kır
class Node {
public:
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;  // weak_ptr kullan!

    void setNext(std::shared_ptr<Node> node) {
        next = node;
        if (node) {
            node->prev = shared_from_this();
        }
    }
};

// enable_shared_from_this kullanımı
class Observer : public std::enable_shared_from_this<Observer> {
public:
    void subscribe(class Subject& subject);
};

}  // namespace myproject
```

### RAII Pattern

```cpp
namespace myproject {

// Dosya için RAII wrapper
class FileHandle {
public:
    explicit FileHandle(const std::string& path, const char* mode = "r")
        : handle_(std::fopen(path.c_str(), mode)) {
        if (!handle_) {
            throw std::runtime_error("Failed to open file: " + path);
        }
    }

    ~FileHandle() {
        if (handle_) {
            std::fclose(handle_);
        }
    }

    // Move only
    FileHandle(FileHandle&& other) noexcept : handle_(other.handle_) {
        other.handle_ = nullptr;
    }

    FileHandle& operator=(FileHandle&& other) noexcept {
        if (this != &other) {
            if (handle_) std::fclose(handle_);
            handle_ = other.handle_;
            other.handle_ = nullptr;
        }
        return *this;
    }

    // No copy
    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;

    FILE* get() const noexcept { return handle_; }
    explicit operator bool() const noexcept { return handle_ != nullptr; }

private:
    FILE* handle_;
};

// Lock için RAII wrapper
class ScopedLock {
public:
    explicit ScopedLock(std::mutex& mutex) : mutex_(mutex) {
        mutex_.lock();
    }

    ~ScopedLock() {
        mutex_.unlock();
    }

    ScopedLock(const ScopedLock&) = delete;
    ScopedLock& operator=(const ScopedLock&) = delete;

private:
    std::mutex& mutex_;
};

// Scope guard (cleanup action)
template <typename Func>
class ScopeGuard {
public:
    explicit ScopeGuard(Func func) : func_(std::move(func)), active_(true) {}

    ~ScopeGuard() {
        if (active_) func_();
    }

    void dismiss() noexcept { active_ = false; }

    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;

private:
    Func func_;
    bool active_;
};

template <typename Func>
ScopeGuard<Func> makeScopeGuard(Func func) {
    return ScopeGuard<Func>(std::move(func));
}

// Kullanım
void example() {
    auto* resource = acquireResource();
    auto guard = makeScopeGuard([&]() { releaseResource(resource); });

    // İşlemler...
    // Başarılıysa:
    // guard.dismiss();
    // Başarısızsa otomatik cleanup
}

}  // namespace myproject
```

### Object Pool

```cpp
#include <memory>
#include <queue>
#include <mutex>

namespace myproject {

template <typename T>
class ObjectPool {
public:
    explicit ObjectPool(size_t initialSize = 10) {
        for (size_t i = 0; i < initialSize; ++i) {
            pool_.push(std::make_unique<T>());
        }
    }

    // Nesne al
    std::unique_ptr<T, std::function<void(T*)>> acquire() {
        std::lock_guard<std::mutex> lock(mutex_);

        if (pool_.empty()) {
            pool_.push(std::make_unique<T>());
        }

        auto ptr = std::move(pool_.front());
        pool_.pop();

        // Custom deleter ile geri dönüş
        return {ptr.release(), [this](T* p) {
            std::lock_guard<std::mutex> lock(mutex_);
            pool_.push(std::unique_ptr<T>(p));
        }};
    }

    [[nodiscard]] size_t available() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return pool_.size();
    }

private:
    std::queue<std::unique_ptr<T>> pool_;
    mutable std::mutex mutex_;
};

}  // namespace myproject
```

---

## 8. Test Yazımı

### tests/CMakeLists.txt

```cmake
# Google Test'i bul veya indir
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)
FetchContent_MakeAvailable(googletest)

# Test executable
add_executable(myproject_tests
    unit/test_types.cpp
    unit/test_logger.cpp
    integration/test_system.cpp
)

target_link_libraries(myproject_tests
    PRIVATE
        myproject_lib
        GTest::gtest
        GTest::gtest_main
        GTest::gmock
)

# Test discovery
include(GoogleTest)
gtest_discover_tests(myproject_tests)
```

### Unit Test Örneği

```cpp
// tests/unit/test_calculator.cpp

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "myproject/math/calculator.hpp"

namespace myproject::math::test {

// Test Fixture
class CalculatorTest : public ::testing::Test {
protected:
    void SetUp() override {
        calc_ = std::make_unique<Calculator>();
    }

    void TearDown() override {
        calc_.reset();
    }

    std::unique_ptr<Calculator> calc_;
};

// Temel testler
TEST_F(CalculatorTest, AddPositiveNumbers) {
    EXPECT_EQ(calc_->add(2, 3), 5);
    EXPECT_EQ(calc_->add(0, 0), 0);
}

TEST_F(CalculatorTest, AddNegativeNumbers) {
    EXPECT_EQ(calc_->add(-2, -3), -5);
    EXPECT_EQ(calc_->add(-2, 3), 1);
}

TEST_F(CalculatorTest, DivideByZeroThrows) {
    EXPECT_THROW(calc_->divide(10, 0), std::invalid_argument);
}

TEST_F(CalculatorTest, DivideNormal) {
    EXPECT_DOUBLE_EQ(calc_->divide(10, 2), 5.0);
    EXPECT_NEAR(calc_->divide(1, 3), 0.333, 0.001);
}

// Parametreli test
class AdditionTest : public ::testing::TestWithParam<std::tuple<int, int, int>> {};

TEST_P(AdditionTest, AddsCorrectly) {
    auto [a, b, expected] = GetParam();
    Calculator calc;
    EXPECT_EQ(calc.add(a, b), expected);
}

INSTANTIATE_TEST_SUITE_P(
    AdditionCases,
    AdditionTest,
    ::testing::Values(
        std::make_tuple(1, 1, 2),
        std::make_tuple(-1, 1, 0),
        std::make_tuple(100, 200, 300),
        std::make_tuple(0, 0, 0)
    )
);

// Mock kullanımı
class MockDatabase {
public:
    MOCK_METHOD(bool, connect, (const std::string& host), ());
    MOCK_METHOD(int, query, (const std::string& sql), ());
    MOCK_METHOD(void, disconnect, (), ());
};

class DataProcessorTest : public ::testing::Test {
protected:
    MockDatabase mockDb_;
};

TEST_F(DataProcessorTest, ProcessesDataCorrectly) {
    EXPECT_CALL(mockDb_, connect("localhost"))
        .Times(1)
        .WillOnce(::testing::Return(true));

    EXPECT_CALL(mockDb_, query("SELECT * FROM users"))
        .Times(1)
        .WillOnce(::testing::Return(42));

    EXPECT_CALL(mockDb_, disconnect())
        .Times(1);

    // DataProcessor sınıfı mockDb_ kullanır
    // DataProcessor processor(&mockDb_);
    // auto result = processor.process();
    // EXPECT_EQ(result, 42);
}

// Matcher kullanımı
TEST(StringTest, ContainsSubstring) {
    std::string text = "Hello, World!";
    EXPECT_THAT(text, ::testing::HasSubstr("World"));
    EXPECT_THAT(text, ::testing::StartsWith("Hello"));
    EXPECT_THAT(text, ::testing::EndsWith("!"));
}

TEST(VectorTest, ContainsElements) {
    std::vector<int> v = {1, 2, 3, 4, 5};
    EXPECT_THAT(v, ::testing::Contains(3));
    EXPECT_THAT(v, ::testing::ElementsAre(1, 2, 3, 4, 5));
    EXPECT_THAT(v, ::testing::SizeIs(5));
}

}  // namespace myproject::math::test
```

### Integration Test

```cpp
// tests/integration/test_system.cpp

#include <gtest/gtest.h>
#include "myproject/myproject.hpp"

namespace myproject::integration::test {

class SystemTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Test ortamını hazırla
        testDir_ = std::filesystem::temp_directory_path() / "myproject_test";
        std::filesystem::create_directories(testDir_);
    }

    void TearDown() override {
        // Temizle
        std::filesystem::remove_all(testDir_);
    }

    std::filesystem::path testDir_;
};

TEST_F(SystemTest, FullWorkflow) {
    // 1. Sistem başlat
    auto system = System::create();
    ASSERT_TRUE(system != nullptr);

    // 2. Konfigürasyon yükle
    auto configPath = testDir_ / "config.json";
    createTestConfig(configPath);
    ASSERT_TRUE(system->loadConfig(configPath));

    // 3. İşlem yap
    auto result = system->process(testData_);
    EXPECT_TRUE(result.isOk());

    // 4. Sonuçları doğrula
    auto output = system->getOutput();
    EXPECT_EQ(output.size(), expectedSize_);
}

}  // namespace myproject::integration::test
```

### Benchmark Test

```cpp
// tests/benchmark/bench_algorithm.cpp

#include <benchmark/benchmark.h>
#include "myproject/algorithm.hpp"

static void BM_Sort(benchmark::State& state) {
    std::vector<int> data(state.range(0));
    std::iota(data.begin(), data.end(), 0);
    std::shuffle(data.begin(), data.end(), std::mt19937{42});

    for (auto _ : state) {
        auto copy = data;
        myproject::sort(copy);
        benchmark::DoNotOptimize(copy);
    }

    state.SetComplexityN(state.range(0));
}

BENCHMARK(BM_Sort)
    ->Range(8, 8 << 10)
    ->Complexity(benchmark::oN);

static void BM_Search(benchmark::State& state) {
    std::vector<int> data(state.range(0));
    std::iota(data.begin(), data.end(), 0);
    int target = state.range(0) / 2;

    for (auto _ : state) {
        auto result = myproject::binarySearch(data, target);
        benchmark::DoNotOptimize(result);
    }

    state.SetComplexityN(state.range(0));
}

BENCHMARK(BM_Search)
    ->Range(8, 8 << 20)
    ->Complexity(benchmark::oLogN);

BENCHMARK_MAIN();
```

---

## 9. Dokümantasyon

### Doxygen Yapılandırması (Doxyfile)

```
# Proje bilgileri
PROJECT_NAME           = "MyProject"
PROJECT_NUMBER         = "1.0.0"
PROJECT_BRIEF          = "Profesyonel C++ Projesi"
OUTPUT_DIRECTORY       = docs/api

# Giriş dosyaları
INPUT                  = include src README.md
FILE_PATTERNS          = *.hpp *.cpp *.md
RECURSIVE              = YES
EXCLUDE_PATTERNS       = */build/* */third_party/*

# Çıktı formatları
GENERATE_HTML          = YES
GENERATE_LATEX         = NO
HTML_OUTPUT            = html

# Kod özellikleri
EXTRACT_ALL            = YES
EXTRACT_PRIVATE        = NO
EXTRACT_STATIC         = YES

# Grafikler
HAVE_DOT               = YES
CALL_GRAPH             = YES
CALLER_GRAPH           = YES
CLASS_DIAGRAMS         = YES

# Markdown
USE_MDFILE_AS_MAINPAGE = README.md
MARKDOWN_SUPPORT       = YES
```

### Doxygen Yorum Formatı

```cpp
/**
 * @file calculator.hpp
 * @brief Matematiksel hesaplama fonksiyonları
 * @author Ahmet Yılmaz
 * @date 2024-01-01
 * @version 1.0
 */

#pragma once

namespace myproject::math {

/**
 * @class Calculator
 * @brief Temel aritmetik işlemler için hesap makinesi
 *
 * Bu sınıf temel matematiksel işlemleri gerçekleştirir.
 * Thread-safe değildir.
 *
 * @note Büyük sayılarla çalışırken taşma kontrolü yapın.
 *
 * @example
 * @code
 * Calculator calc;
 * int result = calc.add(5, 3);  // 8
 * double div = calc.divide(10, 3);  // 3.333...
 * @endcode
 *
 * @see AdvancedCalculator
 */
class Calculator {
public:
    /**
     * @brief Varsayılan constructor
     */
    Calculator() = default;

    /**
     * @brief İki sayıyı toplar
     *
     * @param[in] a İlk sayı
     * @param[in] b İkinci sayı
     * @return Toplam değer
     *
     * @pre a ve b int aralığında olmalı
     * @post Sonuç int aralığında
     *
     * @throws std::overflow_error Taşma durumunda
     *
     * @par Complexity
     * O(1)
     */
    [[nodiscard]] int add(int a, int b) const;

    /**
     * @brief İki sayıyı böler
     *
     * @param[in] dividend Bölünen
     * @param[in] divisor Bölen
     * @return Bölüm sonucu
     *
     * @throws std::invalid_argument divisor sıfırsa
     *
     * @warning Sıfıra bölme exception fırlatır
     */
    [[nodiscard]] double divide(int dividend, int divisor) const;

    /**
     * @brief Faktöriyel hesaplar
     *
     * @tparam T Sayısal tip (integral)
     * @param n Hesaplanacak sayı (n >= 0)
     * @return n!
     *
     * @throws std::invalid_argument n < 0 ise
     */
    template <typename T>
    [[nodiscard]] T factorial(T n) const;

private:
    /// @brief Önbellek boyutu
    static constexpr size_t CACHE_SIZE = 100;

    /// @brief Faktöriyel önbelleği
    mutable std::array<int, CACHE_SIZE> cache_{};
};

/**
 * @enum Operation
 * @brief Desteklenen matematiksel işlemler
 */
enum class Operation {
    Add,       ///< Toplama işlemi
    Subtract,  ///< Çıkarma işlemi
    Multiply,  ///< Çarpma işlemi
    Divide     ///< Bölme işlemi
};

/**
 * @brief İşlem tipini string'e çevirir
 *
 * @param[in] op İşlem tipi
 * @return İşlem adı
 *
 * @relatesalso Operation
 */
[[nodiscard]] std::string_view operationToString(Operation op);

}  // namespace myproject::math
```

### README.md Şablonu

```markdown
# MyProject

![Build Status](https://github.com/user/myproject/workflows/CI/badge.svg)
![License](https://img.shields.io/badge/license-MIT-blue.svg)
![C++ Standard](https://img.shields.io/badge/C%2B%2B-17-blue.svg)

Profesyonel C++ projesi açıklaması.

## Özellikler

- ✅ Modern C++17 desteği
- ✅ Cross-platform (Windows, Linux, macOS)
- ✅ Kapsamlı test coverage
- ✅ Doxygen dokümantasyonu

## Gereksinimler

- CMake 3.16+
- C++17 uyumlu compiler (GCC 9+, Clang 10+, MSVC 2019+)
- (Opsiyonel) Doxygen, Graphviz

## Kurulum

### Kaynak Koddan

\`\`\`bash
git clone https://github.com/user/myproject.git
cd myproject
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
sudo cmake --install .
\`\`\`

### vcpkg ile

\`\`\`bash
vcpkg install myproject
\`\`\`

## Kullanım

### Temel Örnek

\`\`\`cpp
#include <myproject/myproject.hpp>

int main() {
    myproject::Engine engine;
    engine.initialize();
    engine.run();
    return 0;
}
\`\`\`

### CMake Entegrasyonu

\`\`\`cmake
find_package(myproject REQUIRED)
target_link_libraries(your_app PRIVATE myproject::myproject)
\`\`\`

## API Dokümantasyonu

[Online Dokümantasyon](https://user.github.io/myproject/)

## Katkıda Bulunma

1. Fork edin
2. Feature branch oluşturun (`git checkout -b feature/amazing`)
3. Commit edin (`git commit -m 'Add amazing feature'`)
4. Push edin (`git push origin feature/amazing`)
5. Pull Request açın

## Lisans

MIT License - Detaylar için [LICENSE](LICENSE) dosyasına bakın.
```

---

## 10. Versiyon Kontrolü (Git)

### .gitignore

```gitignore
# Build
build/
cmake-build-*/
out/

# IDE
.idea/
.vscode/
*.swp
*.swo
*~

# Compiled
*.o
*.obj
*.a
*.lib
*.so
*.dll
*.dylib
*.exe

# CMake
CMakeCache.txt
CMakeFiles/
cmake_install.cmake
Makefile
*.cmake
!cmake/*.cmake

# Package managers
vcpkg_installed/
conan/

# Documentation
docs/api/html/
docs/api/latex/

# Test
Testing/
*.gcov
*.gcda
*.gcno
coverage/

# OS
.DS_Store
Thumbs.db
```

### Git Workflow

```bash
# Ana branch'ler
main        # Kararlı, production-ready
develop     # Geliştirme branch'i

# Feature branch
git checkout -b feature/user-authentication develop
# ... çalış ...
git commit -m "feat: add user login functionality"
git push origin feature/user-authentication
# PR aç -> develop'a merge

# Release branch
git checkout -b release/1.0.0 develop
# ... son düzenlemeler ...
git checkout main
git merge release/1.0.0
git tag -a v1.0.0 -m "Release 1.0.0"
git checkout develop
git merge release/1.0.0

# Hotfix branch
git checkout -b hotfix/critical-bug main
# ... düzelt ...
git checkout main
git merge hotfix/critical-bug
git tag -a v1.0.1 -m "Hotfix 1.0.1"
git checkout develop
git merge hotfix/critical-bug
```

### Commit Mesaj Formatı (Conventional Commits)

```
<type>(<scope>): <description>

[optional body]

[optional footer(s)]
```

**Tipler:**
- `feat`: Yeni özellik
- `fix`: Bug düzeltme
- `docs`: Dokümantasyon
- `style`: Formatlama
- `refactor`: Kod yeniden düzenleme
- `perf`: Performans iyileştirme
- `test`: Test ekleme/düzeltme
- `build`: Build sistemi değişikliği
- `ci`: CI yapılandırması
- `chore`: Diğer değişiklikler

**Örnekler:**

```
feat(auth): add JWT token validation

- Implement token parsing
- Add expiration check
- Include refresh token support

Closes #123
```

```
fix(parser): handle empty input gracefully

Previously, empty strings caused segfault.
Now returns empty result.
```

---

## 11. Bağımlılık Yönetimi

### vcpkg

```bash
# vcpkg kurulumu
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh

# Paket kurulumu
./vcpkg install fmt spdlog nlohmann-json gtest

# CMake entegrasyonu
cmake .. -DCMAKE_TOOLCHAIN_FILE=/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
```

### vcpkg.json (Manifest Mode)

```json
{
    "name": "myproject",
    "version": "1.0.0",
    "dependencies": [
        "fmt",
        "spdlog",
        "nlohmann-json",
        {
            "name": "gtest",
            "features": ["gmock"]
        }
    ],
    "builtin-baseline": "c9140a3b500812ad3206317885860d9553b93f13"
}
```

### Conan

```ini
# conanfile.txt
[requires]
fmt/9.1.0
spdlog/1.11.0
nlohmann_json/3.11.2
gtest/1.12.1

[generators]
CMakeDeps
CMakeToolchain

[options]
gtest:build_gmock=True
```

```bash
# Conan kullanımı
conan install . --output-folder=build --build=missing
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake
```

### FetchContent (CMake)

```cmake
include(FetchContent)

# fmt kütüphanesi
FetchContent_Declare(
    fmt
    GIT_REPOSITORY https://github.com/fmtlib/fmt.git
    GIT_TAG 9.1.0
)
FetchContent_MakeAvailable(fmt)

# spdlog kütüphanesi
FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.11.0
)
FetchContent_MakeAvailable(spdlog)

# Kullanım
target_link_libraries(myproject PRIVATE fmt::fmt spdlog::spdlog)
```

---

## 12. CI/CD Pipeline

### GitHub Actions

```yaml
# .github/workflows/ci.yml
name: CI

on:
  push:
    branches: [main, develop]
  pull_request:
    branches: [main, develop]

jobs:
  build:
    runs-on: ${{ matrix.os }}
    strategy:
      matrix:
        os: [ubuntu-latest, windows-latest, macos-latest]
        build_type: [Debug, Release]
        compiler: [gcc, clang, msvc]
        exclude:
          - os: ubuntu-latest
            compiler: msvc
          - os: macos-latest
            compiler: msvc
          - os: windows-latest
            compiler: gcc
          - os: windows-latest
            compiler: clang

    steps:
      - uses: actions/checkout@v3

      - name: Install dependencies (Ubuntu)
        if: runner.os == 'Linux'
        run: |
          sudo apt-get update
          sudo apt-get install -y ninja-build

      - name: Configure CMake
        run: |
          cmake -B build \
            -DCMAKE_BUILD_TYPE=${{ matrix.build_type }} \
            -DMYPROJECT_BUILD_TESTS=ON

      - name: Build
        run: cmake --build build --config ${{ matrix.build_type }} -j2

      - name: Test
        working-directory: build
        run: ctest -C ${{ matrix.build_type }} --output-on-failure

  coverage:
    runs-on: ubuntu-latest
    needs: build
    steps:
      - uses: actions/checkout@v3

      - name: Install lcov
        run: sudo apt-get install -y lcov

      - name: Configure with coverage
        run: |
          cmake -B build \
            -DCMAKE_BUILD_TYPE=Debug \
            -DMYPROJECT_ENABLE_COVERAGE=ON

      - name: Build
        run: cmake --build build -j2

      - name: Run tests
        run: ctest --test-dir build --output-on-failure

      - name: Generate coverage report
        run: |
          lcov --capture --directory build --output-file coverage.info
          lcov --remove coverage.info '/usr/*' --output-file coverage.info

      - name: Upload coverage
        uses: codecov/codecov-action@v3
        with:
          files: coverage.info

  sanitizers:
    runs-on: ubuntu-latest
    strategy:
      matrix:
        sanitizer: [address, thread, undefined]
    steps:
      - uses: actions/checkout@v3

      - name: Configure with sanitizer
        run: |
          cmake -B build \
            -DCMAKE_BUILD_TYPE=Debug \
            -DMYPROJECT_ENABLE_SANITIZERS=ON \
            -DENABLE_SANITIZER_${{ matrix.sanitizer }}=ON

      - name: Build
        run: cmake --build build -j2

      - name: Test
        run: ctest --test-dir build --output-on-failure

  static-analysis:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3

      - name: Install clang-tidy
        run: sudo apt-get install -y clang-tidy

      - name: Run clang-tidy
        run: |
          cmake -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
          clang-tidy -p build src/*.cpp

  format-check:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3

      - name: Install clang-format
        run: sudo apt-get install -y clang-format

      - name: Check formatting
        run: |
          find src include -name '*.cpp' -o -name '*.hpp' | \
            xargs clang-format --dry-run --Werror
```

### GitLab CI

```yaml
# .gitlab-ci.yml
stages:
  - build
  - test
  - deploy

variables:
  CMAKE_BUILD_TYPE: Release

.build_template: &build_template
  stage: build
  script:
    - mkdir build && cd build
    - cmake .. -DCMAKE_BUILD_TYPE=$CMAKE_BUILD_TYPE
    - cmake --build . -j$(nproc)
  artifacts:
    paths:
      - build/

build:linux:
  <<: *build_template
  image: gcc:latest

build:windows:
  <<: *build_template
  tags:
    - windows

test:
  stage: test
  image: gcc:latest
  dependencies:
    - build:linux
  script:
    - cd build
    - ctest --output-on-failure

deploy:docs:
  stage: deploy
  image: alpine:latest
  script:
    - apk add doxygen graphviz
    - doxygen docs/Doxyfile
  artifacts:
    paths:
      - docs/api/html/
  only:
    - main
```

---

## 13. Performans ve Optimizasyon

### Profiling Araçları

```bash
# Valgrind (Memory profiling)
valgrind --tool=memcheck --leak-check=full ./myprogram

# Cachegrind (Cache profiling)
valgrind --tool=cachegrind ./myprogram

# Callgrind (Call graph)
valgrind --tool=callgrind ./myprogram
kcachegrind callgrind.out.*

# perf (Linux)
perf record ./myprogram
perf report

# gprof
g++ -pg -o myprogram main.cpp
./myprogram
gprof myprogram gmon.out > analysis.txt
```

### Performans İpuçları

```cpp
// 1. const reference ile parametre geçir
void process(const std::vector<int>& data);  // İyi
void process(std::vector<int> data);          // Kopya oluşur

// 2. Reserve kullan
std::vector<int> v;
v.reserve(1000);  // Tek allocation
for (int i = 0; i < 1000; ++i) {
    v.push_back(i);
}

// 3. Move semantics
std::vector<std::string> getStrings();
auto strings = getStrings();  // Move (copy değil)

// 4. emplace_back vs push_back
v.push_back(MyClass(1, 2));     // Construct + move
v.emplace_back(1, 2);           // In-place construct

// 5. String concatenation
// Kötü
std::string result;
for (const auto& s : strings) {
    result += s;  // Her seferinde reallocation
}

// İyi
std::string result;
size_t totalSize = 0;
for (const auto& s : strings) totalSize += s.size();
result.reserve(totalSize);
for (const auto& s : strings) result += s;

// 6. Cache-friendly kod
// Kötü (column-major access)
for (int j = 0; j < cols; ++j)
    for (int i = 0; i < rows; ++i)
        matrix[i][j] = 0;

// İyi (row-major access)
for (int i = 0; i < rows; ++i)
    for (int j = 0; j < cols; ++j)
        matrix[i][j] = 0;

// 7. Inline hint
inline int fastAdd(int a, int b) {
    return a + b;
}

// 8. constexpr (derleme zamanı)
constexpr int factorial(int n) {
    return n <= 1 ? 1 : n * factorial(n - 1);
}
constexpr int fact5 = factorial(5);  // Derleme zamanında

// 9. std::string_view
void process(std::string_view sv);  // Allocation yok
process("literal");
process(std::string("dynamic"));

// 10. Small Buffer Optimization (SBO) farkındalığı
// std::string ve std::function küçük veriler için heap kullanmaz
```

### Compiler Optimizasyonları

```cmake
# CMakeLists.txt
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    # Link Time Optimization
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
    
    # Platform-specific
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(-O3 -march=native -flto)
    elseif(MSVC)
        add_compile_options(/O2 /GL)
        add_link_options(/LTCG)
    endif()
endif()
```

---

## 14. Güvenlik

### Güvenli Kodlama Pratikleri

```cpp
// 1. Buffer overflow önleme
char buffer[100];
// Kötü
strcpy(buffer, userInput);
// İyi
strncpy(buffer, userInput, sizeof(buffer) - 1);
buffer[sizeof(buffer) - 1] = '\0';
// En iyi: std::string kullan

// 2. Integer overflow kontrolü
#include <limits>
bool safeAdd(int a, int b, int& result) {
    if (a > 0 && b > std::numeric_limits<int>::max() - a) {
        return false;  // Overflow
    }
    if (a < 0 && b < std::numeric_limits<int>::min() - a) {
        return false;  // Underflow
    }
    result = a + b;
    return true;
}

// 3. Format string güvenliği
// Kötü
printf(userInput);  // Format string attack!
// İyi
printf("%s", userInput);
// En iyi: fmt veya iostream kullan

// 4. SQL Injection önleme
// Prepared statements kullan, string concatenation değil

// 5. Path traversal önleme
std::filesystem::path sanitizePath(const std::string& input) {
    auto path = std::filesystem::weakly_canonical(input);
    auto base = std::filesystem::weakly_canonical("/allowed/dir");
    
    auto relative = std::filesystem::relative(path, base);
    if (relative.string().starts_with("..")) {
        throw std::invalid_argument("Path traversal attempt");
    }
    return path;
}

// 6. Memory scrubbing
void secureZero(void* ptr, size_t size) {
    volatile unsigned char* p = static_cast<volatile unsigned char*>(ptr);
    while (size--) {
        *p++ = 0;
    }
}

// 7. RAII ile güvenli kaynak yönetimi
class SecureBuffer {
public:
    explicit SecureBuffer(size_t size) 
        : data_(new unsigned char[size]), size_(size) {}
    
    ~SecureBuffer() {
        secureZero(data_.get(), size_);
    }
    
    // Move only
    SecureBuffer(SecureBuffer&&) = default;
    SecureBuffer& operator=(SecureBuffer&&) = default;
    SecureBuffer(const SecureBuffer&) = delete;
    SecureBuffer& operator=(const SecureBuffer&) = delete;
    
private:
    std::unique_ptr<unsigned char[]> data_;
    size_t size_;
};
```

### Static Analysis

```bash
# Clang Static Analyzer
scan-build cmake ..
scan-build make

# Cppcheck
cppcheck --enable=all --error-exitcode=1 src/

# PVS-Studio
pvs-studio-analyzer analyze -o log.log
plog-converter -t errorfile log.log
```

---

## 15. Örnek Proje

### Tam Çalışan Mini Proje

Aşağıda tam çalışan bir mini proje örneği bulunmaktadır:

**Proje Yapısı:**
```
calculator/
├── CMakeLists.txt
├── include/
│   └── calculator/
│       └── calculator.hpp
├── src/
│   ├── calculator.cpp
│   └── main.cpp
└── tests/
    └── test_calculator.cpp
```

**CMakeLists.txt:**
```cmake
cmake_minimum_required(VERSION 3.16)
project(Calculator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Kütüphane
add_library(calculator_lib src/calculator.cpp)
target_include_directories(calculator_lib PUBLIC include)

# Uygulama
add_executable(calculator src/main.cpp)
target_link_libraries(calculator PRIVATE calculator_lib)

# Testler
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    enable_testing()
    
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.12.1
    )
    FetchContent_MakeAvailable(googletest)
    
    add_executable(calculator_tests tests/test_calculator.cpp)
    target_link_libraries(calculator_tests 
        PRIVATE calculator_lib GTest::gtest_main)
    
    include(GoogleTest)
    gtest_discover_tests(calculator_tests)
endif()
```

**include/calculator/calculator.hpp:**
```cpp
#pragma once

#include <stdexcept>
#include <string_view>

namespace calc {

enum class Operation { Add, Subtract, Multiply, Divide };

class Calculator {
public:
    [[nodiscard]] double calculate(double a, double b, Operation op) const;
    [[nodiscard]] double add(double a, double b) const noexcept;
    [[nodiscard]] double subtract(double a, double b) const noexcept;
    [[nodiscard]] double multiply(double a, double b) const noexcept;
    [[nodiscard]] double divide(double a, double b) const;
};

[[nodiscard]] std::string_view operationName(Operation op) noexcept;

}  // namespace calc
```

**src/calculator.cpp:**
```cpp
#include "calculator/calculator.hpp"

namespace calc {

double Calculator::calculate(double a, double b, Operation op) const {
    switch (op) {
        case Operation::Add:      return add(a, b);
        case Operation::Subtract: return subtract(a, b);
        case Operation::Multiply: return multiply(a, b);
        case Operation::Divide:   return divide(a, b);
    }
    throw std::invalid_argument("Unknown operation");
}

double Calculator::add(double a, double b) const noexcept {
    return a + b;
}

double Calculator::subtract(double a, double b) const noexcept {
    return a - b;
}

double Calculator::multiply(double a, double b) const noexcept {
    return a * b;
}

double Calculator::divide(double a, double b) const {
    if (b == 0.0) {
        throw std::invalid_argument("Division by zero");
    }
    return a / b;
}

std::string_view operationName(Operation op) noexcept {
    switch (op) {
        case Operation::Add:      return "Addition";
        case Operation::Subtract: return "Subtraction";
        case Operation::Multiply: return "Multiplication";
        case Operation::Divide:   return "Division";
    }
    return "Unknown";
}

}  // namespace calc
```

**src/main.cpp:**
```cpp
#include "calculator/calculator.hpp"
#include <iostream>

int main() {
    calc::Calculator calculator;

    try {
        std::cout << "5 + 3 = " << calculator.add(5, 3) << "\n";
        std::cout << "5 - 3 = " << calculator.subtract(5, 3) << "\n";
        std::cout << "5 * 3 = " << calculator.multiply(5, 3) << "\n";
        std::cout << "5 / 3 = " << calculator.divide(5, 3) << "\n";
        
        // Hata testi
        std::cout << "5 / 0 = " << calculator.divide(5, 0) << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}
```

**tests/test_calculator.cpp:**
```cpp
#include <gtest/gtest.h>
#include "calculator/calculator.hpp"

namespace calc::test {

class CalculatorTest : public ::testing::Test {
protected:
    Calculator calc;
};

TEST_F(CalculatorTest, AddPositiveNumbers) {
    EXPECT_DOUBLE_EQ(calc.add(2, 3), 5);
}

TEST_F(CalculatorTest, SubtractNumbers) {
    EXPECT_DOUBLE_EQ(calc.subtract(5, 3), 2);
}

TEST_F(CalculatorTest, MultiplyNumbers) {
    EXPECT_DOUBLE_EQ(calc.multiply(4, 3), 12);
}

TEST_F(CalculatorTest, DivideNumbers) {
    EXPECT_DOUBLE_EQ(calc.divide(10, 2), 5);
}

TEST_F(CalculatorTest, DivideByZeroThrows) {
    EXPECT_THROW(calc.divide(5, 0), std::invalid_argument);
}

TEST_F(CalculatorTest, CalculateWithOperation) {
    EXPECT_DOUBLE_EQ(calc.calculate(10, 5, Operation::Add), 15);
    EXPECT_DOUBLE_EQ(calc.calculate(10, 5, Operation::Subtract), 5);
}

}  // namespace calc::test
```

**Derleme ve Çalıştırma:**
```bash
mkdir build && cd build
cmake ..
cmake --build .
./calculator
ctest --output-on-failure
```

---

## Sonuç

Profesyonel bir C++ projesi için:

1. ✅ **İyi bir proje yapısı** oluşturun
2. ✅ **CMake** build sistemi kullanın
3. ✅ **Kodlama standartları** belirleyin
4. ✅ **Test yazın** (unit, integration, benchmark)
5. ✅ **Dokümantasyon** oluşturun
6. ✅ **CI/CD** pipeline kurun
7. ✅ **Modern C++** özelliklerini kullanın
8. ✅ **RAII ve smart pointer** tercih edin
9. ✅ **Güvenlik** pratiklerine uyun
10. ✅ **Performans** analizi yapın

Bu rehber, profesyonel kalitede C++ projeleri geliştirmeniz için temel bir çerçeve sunmaktadır.

---

*Son güncelleme: 2024*