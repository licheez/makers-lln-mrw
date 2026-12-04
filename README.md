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

1. Download the library as a ZIP archive from its [GitHub repository](https://github.com/licheez/makers-lln-mrw) (Code > Download ZIP).
2. Open the Arduino IDE.
3. Select **Sketch > Include Library > Add .ZIP Library**.
4. Select the downloaded ZIP archive.

### Include the Library

```cpp
#include <MakersLlnMrw.h>
```

## 💡 Quick Start

The following example demonstrates how a method can return data and
notifications together instead of relying on a single return value.

```cpp
#include <MakersLlnMrw.h>

using namespace makerslln::mrw;

static MethodResult<int> divide(const int dividend, const int divisor)
{
    MethodResult<int> result;

    if (divisor == 0)
    {
        result.addNotification(
            SeverityEnu::Error,
            "Division by zero");

        return result;
    }

    result.setData(dividend / divisor);

    if (dividend % divisor != 0)
    {
        result.addNotification(
            SeverityEnu::Warning,
            "Integer division truncated the result");
    }
    else
    {
        result.addNotification(
            SeverityEnu::Info,
            "Division completed successfully");
    }

    return result;
}
```

The caller can inspect the operation result, check whether data is
available and process individual notifications:

```cpp
void setup()
{
    Serial.begin(9600);

    const auto result = divide(10, 3);

    Serial.print("Success: ");
    Serial.println(result.success() ? "true" : "false");

    Serial.print("Severity: ");
    Serial.println(toChar(result.severity()));

    if (result.hasData())
    {
        Serial.print("Data: ");
        Serial.println(result.data());
    }

    for (uint8_t i = 0; i < result.notificationCount(); ++i)
    {
        const auto& notification = result.notifications()[i];

        Serial.print("[");
        Serial.print(toChar(notification.severity()));
        Serial.print("] ");
        Serial.println(notification.message());
    }
}

void loop()
{
    // Nothing to do.
}
```

Combine the two code blocks into a single Arduino sketch to try the example.

### Understanding the Results

| Operation | Data | Notification severity | Meaning |
|---|---|---|---|
| `divide(10, 2)` | `5` | `Info` | Exact integer division. |
| `divide(10, 3)` | `3` | `Warning` | The fractional part was discarded. |
| `divide(10, 0)` | No data | `Error` | Division by zero was rejected. |

> This example demonstrates result handling for three representative inputs.
> It is not a general-purpose checked integer division implementation.

### API at a Glance

| Method | Purpose |
|---|---|
| `setData(value)` | Attach return data to the result. |
| `hasData()` | Check whether return data is available. |
| `data()` | Access return data after checking its availability. |
| `addNotification(severity, message)` | Attach a severity-based notification. |
| `success()` | Query whether the operation is considered successful. |
| `severity()` | Query the result severity. |
| `notificationCount()` | Retrieve the number of notifications. |
| `notifications()` | Access the notifications. |

## 🔌 Arduino Example

The complete [BasicExecution](examples/BasicExecution/BasicExecution.ino)
example demonstrates all three division scenarios.

1. Install the library using the instructions above.
2. Open the BasicExecution example in the Arduino IDE (or open the `.ino` file directly).
3. Select your Arduino board and serial port.
4. Compile and upload the sketch.
5. Open the Serial Monitor at **9600 baud**.
6. Reset the board if necessary to see the startup output again.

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

For detailed instructions on environment setup, compilation, testing,
coverage, debugging, Arduino upload and publication, see the
[Development Runbook — DEVELOPMENT.md](DEVELOPMENT.md).

### CMake Profiles

| Profile | Purpose |
|---|---|
| Arduino-AVR | AVR development and configuration |
| Native-Tests | Native C++ unit testing |
| Native-Tests-Coverage | Unit testing with code coverage |

### Project Structure

```text
makers-lln-mrw/
├── .idea/                         # Shared CLion project configuration
├── cmake/
├── examples/
│   └── BasicExecution/
│       └── BasicExecution.ino
├── src/
├── tests/
├── .gitignore
├── CMakeLists.txt
├── DEVELOPMENT.md
├── library.properties
├── LICENSE
└── README.md
```

## 🗺️ Roadmap

- [x] Core library implementation
- [x] Native unit testing
- [x] Code coverage configuration
- [x] Independent GitHub repository
- [x] Arduino usage examples
- [x] Development runbook
- [ ] Arduino Lint validation
- [ ] First public release
- [ ] Arduino Library Manager registration
- [ ] Automated CI/CD pipeline

## 🤝 Contributing

Feedback, suggestions, bug reports and contributions
are welcome.

Please use the [GitHub issue tracker](https://github.com/licheez/makers-lln-mrw/issues)
to report problems or propose improvements.

For development and validation procedures, consult [DEVELOPMENT.md](DEVELOPMENT.md).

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

✉️ [contact@makerslln.be](mailto:contact@makerslln.be)

---

*Made for makers, by makers.*
