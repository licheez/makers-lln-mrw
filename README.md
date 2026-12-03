
# 🚀 MakersLLN — MRW

### Method Result Wrapper for Arduino & Embedded C++

![Arduino](https://img.shields.io/badge/Arduino-Compatible-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-11-00599C?logo=cplusplus&logoColor=white)
![Header Only](https://img.shields.io/badge/Library-Header--only-success)
![CMake](https://img.shields.io/badge/Build-CMake-064F8C?logo=cmake&logoColor=white)
![Google Test](https://img.shields.io/badge/Testing-Google%20Test-green)
[![License](https://img.shields.io/github/license/licheez/makers-lln-mrw)](LICENSE)
[![GitHub Release](https://img.shields.io/github/v/release/licheez/makers-lln-mrw)](https://github.com/licheez/makers-lln-mrw/releases)

---

## 🎯 Overview

**MRW (Method Result Wrapper)** is a lightweight, header-only
C++ library designed to standardize method return values
in Arduino and embedded applications.

Rather than returning a simple boolean or a raw value,
MRW provides a structured approach to communicating
operation results, return data and notifications.

The library promotes consistent, robust and maintainable
code across embedded software components.

## ✨ Key Features

- Lightweight, header-only architecture.
- C++11-compatible public library.
- Structured method return values.
- Support for optional result data.
- Severity-based notifications.
- Automatic success and failure evaluation.
- No external runtime library dependencies.
- Native unit testing with Google Test.
- Designed for resource-constrained embedded systems.

## 🧩 Core Components

| Component | Description |
|---|---|
| `MakersLlnMrw.h` | Main library entry point. |
| `MethodResult.h` | Method result representation. |
| `MethodResultBase.h` | Common method result foundation. |
| `MethodResultNotification.h` | Structured result notifications. |
| `SeverityEnu.h` | Notification severity levels. |

## 📦 Installation

### Arduino Library Manager

Publication to the Arduino Library Manager is planned.

### Manual Installation

1. Download the library from its GitHub repository.
2. Open the Arduino IDE.
3. Select **Sketch > Include Library > Add .ZIP Library**.
4. Select the downloaded ZIP archive.

### Include the Library

```cpp
#include <MakersLlnMrw.h>
```

## 🧪 Unit Testing

The library includes native C++ unit tests based on
Google Test.

Unit tests can be executed directly on the development
computer without requiring an Arduino board.

The test suite covers:

- Method result foundations.
- Method result notifications.
- Method result behavior.
- Notification severity levels.

Code coverage analysis is also supported through
a dedicated CMake profile.

## 🛠️ Development Environment

The project is developed and maintained using:

- JetBrains CLion
- CMake
- Ninja
- Arduino CLI
- AVR-GCC
- MinGW
- Google Test
- Git and GitHub

### CMake Profiles

| Profile | Purpose |
|---|---|
| Arduino-AVR | AVR development and configuration |
| Native-Tests | Native C++ unit testing |
| Native-Tests-Coverage | Unit testing with code coverage |

### Project Structure

```text
makers-lln-mrw/
├── cmake/
├── src/
├── tests/
├── CMakeLists.txt
├── library.properties
├── LICENSE
└── README.md
```

## 🗺️ Roadmap

- [x] Core library implementation
- [x] Native unit testing
- [x] Code coverage configuration
- [x] Independent GitHub repository
- [ ] Arduino usage examples
- [ ] Arduino Lint validation
- [ ] First public release
- [ ] Arduino Library Manager registration
- [ ] Automated CI/CD pipeline

## 🤝 Contributing

Feedback, suggestions, bug reports and contributions
are welcome.

Please use the GitHub issue tracker to report problems
or propose improvements.

## 📄 License

This project is distributed under the terms described
in the [LICENSE](LICENSE) file.

## 🏢 About MakersLLN

**Developed and maintained by MakersLLN.**

MakersLLN is a makerspace and technology learning center
located in Louvain-la-Neuve, Belgium, dedicated to
electronics, embedded programming, 3D printing
and digital fabrication.

🌐 [www.makerslln.be](https://makerslln.be)

---

*Made for makers, by makers.*
