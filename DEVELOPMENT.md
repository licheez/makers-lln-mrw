# 🛠️ Development Guide — MakersLLN MRW

> Developer runbook for building, testing, debugging and publishing `makers-lln-mrw`.
> Baseline: 4 December 2026 · First release target: `0.1.0`.

Repository: https://github.com/licheez/makers-lln-mrw

## 📑 Contents

1. [Prerequisites](#-prerequisites)
2. [Environment setup](#-environment-setup)
3. [CMake profiles](#-cmake-profiles)
4. [Native unit tests](#-native-unit-tests)
5. [Code coverage](#-code-coverage)
6. [Debugging](#-debugging)
7. [Arduino compilation and upload](#-arduino-compilation-and-upload)
8. [Serial monitor](#-serial-monitor)
9. [Troubleshooting](#-troubleshooting)
10. [Library validation](#-library-validation)
11. [Publication](#-publication)

## 📦 Prerequisites

- Git and CLion (with CMake and a native C++ toolchain).
- Arduino CLI and the Arduino AVR Boards core.
- GDB for native debugging; a compatible coverage toolchain for coverage analysis.
- Arduino Nano (ATmega328P), USB data cable and Arduino IDE (optional).
- Arduino Lint for release validation.

The project uses C++11 and GoogleTest for native unit tests. Native tests run on the host computer, not on the Nano.

## ⚙️ Environment setup

Clone the standalone library repository and open its root directory in CLion:

```powershell
git clone https://github.com/licheez/makers-lln-mrw.git
cd makers-lln-mrw
git status
```

Verify the tools in a PowerShell terminal:

```powershell
git --version
cmake --version
arduino-cli version
arduino-cli config dump
arduino-cli core list
arduino-cli board list
```

If the AVR core is missing:

```powershell
arduino-cli core update-index
arduino-cli core install arduino:avr
```

In CLion, open **Settings → Build, Execution, Deployment → Toolchains** and verify the native compiler, CMake, build tool and debugger. Then open **CMake** under the same settings category and configure the profiles below.

## 🧩 CMake profiles

| Profile | CMake option | Build directory | Purpose |
| --- | --- | --- | --- |
| `Arduino-AVR` | `-DMAKERS_LLN_NATIVE_TESTS=OFF` | `cmake-build-arduino-avr` | AVR cross-compilation |
| `Native-Tests` | `-DMAKERS_LLN_NATIVE_TESTS=ON` | `cmake-build-native-tests` | Host unit tests and debugging |
| `Native-Tests-Coverage` | `-DMAKERS_LLN_NATIVE_TESTS=ON` plus coverage instrumentation | Dedicated coverage directory | Coverage measurement |

Select the appropriate profile in CLion before building. Keep native and AVR build directories separate because they use different compilers and CMake caches.

The exact coverage flags and toolchain must be checked against the existing working CLion configuration before reproducing that profile on another computer. Profile names and native test options were established in the development workspace; confirm they are also available in this standalone repository.

## 🧪 Native unit tests

From the repository root, provided the standalone CMake configuration exposes the native test option:

```powershell
cmake -S . -B cmake-build-native-tests -DMAKERS_LLN_NATIVE_TESTS=ON
cmake --build cmake-build-native-tests
ctest --test-dir cmake-build-native-tests --output-on-failure
```

For a multi-configuration generator, specify the same configuration for build and test (e.g. `--config Debug` and `-C Debug`, respectively).

In CLion, select `Native-Tests`, build the `makers-lln-mrw-unit-tests` target and run the test executable or configured Google Test/CTest runner. The executable target must be selected in the run configuration.

**Recorded baseline:** 25/25 tests passed on 3 December 2026. Re-run after every code change; the count may grow over time.

## 📊 Code coverage

1. Select the `Native-Tests-Coverage` profile.
2. Build the instrumented native test target.
3. Run the tests with coverage using the configured CLion coverage runner.
4. Inspect line and branch coverage and investigate meaningful untested paths.

**Recorded baseline:** 100% line coverage, 77% branch coverage.

These are historical results, not release thresholds. Exact instrumentation flags and a portable command-line coverage procedure remain to be documented from the working configuration.

## 🐞 Debugging

Use the native test profile with debug symbols. In CLion, open **Run → Edit Configurations**, select or create a native executable configuration and choose `makers-lln-mrw-unit-tests` as the executable target, using the native profile and GDB.

Set a breakpoint in the library or a test, start Debug and inspect variables, call stack and execution flow. A C/C++ application configuration can debug a GoogleTest executable; a Google Test configuration is useful for test-specific integration but is not a publication requirement.

## 🔌 Arduino compilation and upload

### Compile the AVR library target

Select `Arduino-AVR` in CLion and build. The equivalent CMake commands, subject to the standalone repository configuration, are:

```powershell
cmake -S . -B cmake-build-arduino-avr -DMAKERS_LLN_NATIVE_TESTS=OFF
cmake --build cmake-build-arduino-avr
```

### Compile the example

From the standalone library root:

```powershell
arduino-cli compile --fqbn arduino:avr:nano:cpu=atmega328 --library . examples/BasicExecution
```

This selects the standard ATmega328P Nano bootloader configuration. For a Nano requiring the old bootloader, use `arduino:avr:nano:cpu=atmega328old` consistently for compile and upload.

### Upload to the Nano

Close Cura and any serial monitor. Connect the Nano and identify its port:

```powershell
arduino-cli board list
```

Compile and upload together, replacing `COM3` with the detected port:

```powershell
arduino-cli compile --upload --port COM3 --fqbn arduino:avr:nano:cpu=atmega328 --library . examples/BasicExecution
```

Expected result: successful compilation and upload, followed by execution of the example on the physical Nano. The board may reset when the serial monitor opens.

## 🖥️ Serial monitor

Open the serial monitor in Arduino IDE or use Arduino CLI. The example below assumes 9600 baud; use the actual value in `Serial.begin(...)` in `BasicExecution.ino`.

```powershell
arduino-cli monitor --port COM3 --config baudrate=9600
```

Verify the output against the example's expected behaviour. Close the monitor before uploading again. The exact expected output and baud rate should be recorded after checking the final example source.

## 🔧 Troubleshooting

| Symptom | Action |
| --- | --- |
| `arduino-cli` not found | Install Arduino CLI, check PATH, restart CLion or the terminal. |
| AVR core missing | Run `arduino-cli core install arduino:avr`. |
| CMake uses the wrong compiler | Select the correct profile; reset its CMake cache if needed. |
| `Executable is not specified` | Select the native test executable target in Run → Edit Configurations. |
| COM port access denied or busy | Close Cura completely and close other serial monitors. Retry. |
| Nano upload fails with synchronization errors | Verify port, USB data cable, board and bootloader selection. |

### Known issue: UltiMaker Cura locks Arduino serial ports

This issue was diagnosed on Windows with Sysinternals Process Explorer: `UltiMaker-Cura.exe` held the serial device corresponding to COM3. Disabling Cura's USB Printing plugin did not resolve the problem in the tested environment. Closing Cura completely did.

Forum report: https://forum.arduino.cc/t/solved-arduino-com-port-access-denied-ultimaker-cura-locks-serial-ports/1470292

## ✅ Library validation

Before publishing, confirm the standalone repository contains the Arduino library layout:

```text
makers-lln-mrw/
├── library.properties
├── README.md
├── DEVELOPMENT.md
├── LICENSE
├── src/
│   └── MakersLlnMrw.h
└── examples/
    └── BasicExecution/
        └── BasicExecution.ino
```

This is the expected minimum layout, not an exhaustive inventory; retain the CMake files, implementation sources and tests required for development.

Verify `library.properties`, particularly `name`, `version`, `author`, `maintainer`, `sentence`, `paragraph`, `category`, `url`, `architectures` and `includes`. Use `contact@makerslln.be` as the official contact. Confirm the architecture declaration reflects actual compatibility rather than assuming all platforms have been tested.

Run from the root:

```powershell
arduino-lint --compliance strict --library-manager submit
```

Resolve errors and review warnings. Install the library independently in a clean Arduino environment and compile `BasicExecution` without relying on CLion or the monorepo. Avoid duplicate installed copies that could mask packaging errors.

## 🚀 Publication

> Pending procedure: the first release and Library Manager submission have not yet been confirmed as completed.

- [ ] Verify `git status`, README, MIT license, example and metadata.
- [ ] Run native tests, AVR compilation, physical Nano test and Arduino Lint.
- [ ] Validate an independent installation.
- [ ] Confirm `version=0.1.0` in `library.properties`.
- [ ] Commit and push the reviewed changes.
- [ ] Create Git tag `v0.1.0` on the release commit and push it.
- [ ] Create the corresponding GitHub Release.
- [ ] Follow the official Arduino Library Registry submission instructions.
- [ ] Monitor the submission and verify installation via Arduino Library Manager.

Example Git commands after reviewing the diff:

```powershell
git status
git diff
git add -A
git diff --cached
git commit -m "Prepare MRW v0.1.0 release"
git push
git tag -a v0.1.0 -m "MRW v0.1.0"
git push origin v0.1.0
```

Do not create a second tag if it already exists; verify the existing tag instead. Do not include generated build artifacts or local IDE settings unintentionally.

For the first Library Manager registration, follow https://github.com/arduino/library-registry (including its current pull request and URL requirements). Subsequent releases should follow the registry's update process.

## 🔗 References

- Arduino CLI: https://arduino.github.io/arduino-cli/latest/
- Arduino Lint: https://arduino.github.io/arduino-lint/latest/
- Arduino library specification: https://docs.arduino.cc/arduino-cli/library-specification/
- Arduino Library Registry: https://github.com/arduino/library-registry
- CLion documentation: https://www.jetbrains.com/help/clion/

---

Maintained by **MakersLLN** · https://makerslln.be · contact@makerslln.be

Keep this runbook synchronized with verified development procedures. Commands and settings marked as conditional or pending must be validated before being treated as reproducible release instructions.
