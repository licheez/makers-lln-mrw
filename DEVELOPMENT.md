# 🛠️ Development Guide — MakersLLN MRW

> Developer runbook for building, testing, debugging and publishing `makers-lln-mrw`.
> Updated: 4 December 2026 · Revision 4 · First release target: `0.1.0`.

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
11. [Independent installation test](#-independent-installation-test)
12. [Publication](#-publication)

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
arduino-lint --version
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

### Install Arduino Lint on Windows

The following installation was verified on 4 December 2026 with Arduino Lint 1.3.0.

1. Open the [official installation page](https://arduino.github.io/arduino-lint/latest/installation/).
2. Download the Windows 64-bit release archive.
3. Extract `arduino-lint.exe` to `C:\Tools\ArduinoLint` (our local convention, not an Arduino requirement).
4. Verify the executable directly:

```powershell
& "C:\Tools\ArduinoLint\arduino-lint.exe" --version
```

5. Press **Windows + R**, enter `sysdm.cpl`, and open **Advanced → Environment Variables**.
6. Edit the user `Path` variable and add `C:\Tools\ArduinoLint` as a new entry. Preserve existing entries.
7. Close and restart CLion completely to refresh its environment.
8. Verify from the CLion terminal:

```powershell
arduino-lint --version
```

Recorded output:

```text
1.3.0 2024-12-19T08:48:17Z
```

## 🧩 CMake profiles

| Profile | CMake option | Build directory | Purpose |
| --- | --- | --- | --- |
| `Arduino-AVR` | `-DMAKERS_LLN_NATIVE_TESTS=OFF` | `cmake-build-arduino-avr` | AVR cross-compilation |
| `Native-Tests` | `-DMAKERS_LLN_NATIVE_TESTS=ON` | `cmake-build-native-tests` | Host unit tests and debugging |
| `Native-Tests-Coverage` | `-DMAKERS_LLN_NATIVE_TESTS=ON` plus coverage instrumentation | `cmake-build-native-tests-coverage` | Coverage measurement |

Select the appropriate profile in CLion before building. Keep native and AVR build directories separate because they use different compilers and CMake caches.

The shared configuration in `.idea/cmake.xml` was inspected on 4 December 2026. All three profiles are enabled and use the `Debug` configuration, the `MinGW` toolchain and the Ninja generator. No machine-specific absolute paths occur in that file. On another workstation, configure a CLion toolchain named `MinGW`.

Exact CMake generation options:

| Profile | Generation options |
| --- | --- |
| `Arduino-AVR` | `-G Ninja -DMAKERS_LLN_NATIVE_TESTS=OFF` |
| `Native-Tests` | `-G Ninja -DMAKERS_LLN_NATIVE_TESTS=ON` |
| `Native-Tests-Coverage` | `-G Ninja -DMAKERS_LLN_NATIVE_TESTS=ON -DCMAKE_CXX_FLAGS=--coverage -DCMAKE_C_FLAGS=--coverage` |

Inspect the shared settings with:

```powershell
Get-Content .idea/cmake.xml
```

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

These are historical results, not release thresholds. The exact instrumentation flags are recorded in the CMake profiles section above. A portable command-line coverage reporting procedure remains to be validated.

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

Open the serial monitor in Arduino IDE or use Arduino CLI. The current `BasicExecution.ino` explicitly calls `Serial.begin(9600)`. Configure the monitor at 9600 baud and substitute the actual board port for `COM3`.

```powershell
arduino-cli monitor --port COM3 --config baudrate=9600
```

Observed behaviour on Arduino Nano on 4 December 2026:

| Operation | Data | Notification |
| --- | --- | --- |
| `divide(10, 2)` | `5` | Info: Division completed successfully |
| `divide(10, 3)` | `3` | Warning: Integer division truncated the result |
| `divide(10, 0)` | No data | Error: Division by zero |

The success flags and severity characters were verified in Arduino IDE during the independent installation test below. Reset the Nano if the startup output was missed. Close the monitor before uploading again.

## 🔧 Troubleshooting

| Symptom | Action |
| --- | --- |
| `arduino-cli` not found | Install Arduino CLI, check PATH, restart CLion or the terminal. |
| `arduino-lint` not found | Install Arduino Lint, add its directory to the user PATH and restart CLion. |
| Arduino Lint `LS007` | Check whether generated executables are tracked by Git; validate a clean clone rather than deleting development build directories. |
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

### Preflight Git and metadata checks

From the development repository root:

```powershell
git status
git ls-files
Get-Content library.properties
Get-Content README.md -Encoding UTF8
Get-Content examples/BasicExecution/BasicExecution.ino -Encoding UTF8
```

These checks were performed on 4 December 2026. The tracked file list contained no generated executables. `library.properties` declares version `0.1.0`, library name `MakersLlnMrw`, and `architectures=*`; this declaration does not mean every architecture has been tested. The README was subsequently updated with an API example and development guide link. Explicit UTF-8 decoding avoids garbled icons in Windows PowerShell.

### Arduino Lint: strict first-submission validation

```powershell
arduino-lint --compliance strict --library-manager submit
```

`strict` selects the strict compliance level; `submit` selects first-time Library Manager submission rules.

**Observed result on 4 December 2026:** the development directory produced one error (`LS007`) and zero warnings. Six generated `.exe` files under `cmake-build-native-tests` and `cmake-build-native-tests-coverage` triggered the error. The `BasicExecution` sketch passed lint with no errors or warnings. Arduino Lint inspects physical files, including untracked build artifacts. Do not delete the development build directories merely to satisfy lint.

### Validate a clean local clone (verified)

**Verified on 4 December 2026 with Arduino Lint 1.3.0.** Lint a fresh clone of the committed release candidate to avoid generated files and preserve the CLion development workspace.

From the development repository root, review `git status` and commit any intended changes first. A local clone includes committed content, not uncommitted changes. Keep the same PowerShell session throughout.

1. Prepare and inspect the temporary destination:

```powershell
$lintDir = Join-Path $env:TEMP "makers-lln-mrw-lint"
$lintDir
```

If the destination already exists, choose a new destination before cloning.

2. Create the local clone:

```powershell
git clone --local . "$lintDir"
```

Only proceed if cloning succeeds (`done.`).

3. Inspect the clone:

```powershell
Get-ChildItem -Path $lintDir -Force
```

Expect the committed sources, examples, tests, configuration and documentation, without `cmake-build-*` directories.

4. Run strict first-submission validation directly against the clone:

```powershell
arduino-lint --compliance strict --library-manager submit "$lintDir"
```

**Observed result:** zero errors and zero warnings for both the library and `BasicExecution`; the overall result was `Linter results for projects: no errors or warnings`. The LS007 error observed in the development directory was eliminated without deleting any build artifacts.

5. Once the results have been reviewed, verify that `$lintDir` points to the disposable temporary clone (not the development repository), then remove it:

```powershell
Remove-Item -LiteralPath $lintDir -Recurse -Force
Test-Path -LiteralPath $lintDir
```

Expected result: `False`. Cleanup was confirmed by the maintainer on 4 December 2026.

Repeat the clean-clone validation against the final committed release candidate if files change. This check verifies lint compliance, not compilation or acceptance into the Library Manager.

Resolve errors and review warnings. Perform the independent installation test below. Avoid duplicate installed copies that could mask packaging errors.

## 🧰 Independent installation test

**Verified on 4 December 2026:** GitHub ZIP installation, compilation, upload and physical execution using Arduino IDE 2.3.11 and an Arduino Nano (COM3). No CLion or CMake build was required for this workflow.

### Download and install

1. Open https://github.com/licheez/makers-lln-mrw.
2. Select **Code → Download ZIP** and save the archive in Downloads. Do not extract it.
3. In Arduino IDE, select **Sketch → Include Library → Add .ZIP Library…** and select the downloaded archive.
4. Confirm the output `Library installed`.
5. Open **File → Examples → MakersLlnMrw → BasicExecution** under the custom libraries section.

For repeat tests, check for previously installed copies of the library to avoid accidentally compiling against another version. The exact installed library path was not independently audited in this test.

### Compile and upload

1. Select the Arduino Nano and the actual serial port (COM3 in the verified test). Use the processor/bootloader setting appropriate for the board.
2. Click **Verify** and check the compilation output.
3. Close Cura completely if running, then click **Upload**.
4. Open **Serial Monitor**, select **9600 baud**, and reset the board if the startup output was missed.

### 📊 Recorded memory baseline

| Resource | Used | Capacity | Remaining |
| --- | ---: | ---: | ---: |
| Flash (program storage) | 2,636 bytes (8.6%) | 30,720 bytes | 28,084 bytes |
| SRAM (global variables) | 432 bytes (21.1%) | 2,048 bytes | 1,616 bytes |

These figures are for the complete `BasicExecution` sketch, not the isolated cost of MRW. Remaining SRAM is shared by the stack and dynamic allocations; peak runtime usage was not measured. Record the board core and toolchain versions for future controlled comparisons; they were not recorded in this test.

### 🖥️ Verified serial output

```text
MakersLLN MRW - Basic Execution

Example 1: divide(10, 2)
Success: true
Severity: I
Data: 5
[I] Division completed successfully

Example 2: divide(10, 3)
Success: true
Severity: W
Data: 3
[W] Integer division truncated the result

Example 3: divide(10, 0)
Success: false
Severity: E
[E] Division by zero
```

All three scenarios passed on the physical Nano. This validates the tested GitHub ZIP installation on AVR, not every architecture declared in `library.properties`.

### After Library Manager registration

Before testing the indexed release, remove the manually installed MRW copy from the Arduino sketchbook libraries directory after verifying its exact location. Then install the published version through Library Manager and repeat the example test. This follow-up remains pending.

## 🚀 Publication

> Pending procedure: the first release and Library Manager submission have not yet been confirmed as completed.

- [ ] Verify `git status`, README, MIT license, example and metadata.
- [ ] Run native tests, AVR compilation, physical Nano test and Arduino Lint.
- [x] Validate an independent installation (GitHub ZIP, 4 December 2026; repeat for the indexed release).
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
