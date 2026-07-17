# CAN Controller - Zephyr / STM32F3 Discovery

Portfolio firmware for an industrial-style CAN controller on STM32F3 Discovery with Zephyr RTOS, Ztest and a CI/CD-oriented structure.

## Current scope

- Pure controller logic in `application/`
- CAN protocol helpers in `domain/`
- Hardware boundary folders prepared in `ports/` and `adapters/zephyr/`
- Ztest suite for controller behavior in `tests/unit/controller/`

## Build firmware

From the Zephyr workspace:

```powershell
cd C:\zephyr-work\zephyrproject
C:\zephyr-work\venv\Scripts\west.exe build -p always -b stm32f3_disco C:\zephyr-work\can-controller --build-dir C:\zephyr-work\can-controller\build\stm32f3_disco
```

## Flash firmware

```powershell
cd C:\zephyr-work\zephyrproject
C:\zephyr-work\venv\Scripts\west.exe flash --build-dir C:\zephyr-work\can-controller\build\stm32f3_disco
```

## Build Ztest suite for STM32F3 Discovery

```powershell
cd C:\zephyr-work\zephyrproject
C:\zephyr-work\venv\Scripts\west.exe build -p always -b stm32f3_disco C:\zephyr-work\can-controller\tests\unit\controller --build-dir C:\zephyr-work\can-controller\build\unit_controller_stm32
```

## Native test note

`native_sim` is not supported by Zephyr on native Windows because it uses Zephyr's POSIX architecture, which requires Linux. Run the native Ztest/Twister workflow from WSL or Linux:

```bash
west build -p always -b native_sim /mnt/c/zephyr-work/can-controller/tests/unit/controller --build-dir /mnt/c/zephyr-work/can-controller/build/unit_controller
west build -t run --build-dir /mnt/c/zephyr-work/can-controller/build/unit_controller
west twister -T /mnt/c/zephyr-work/can-controller/tests -p native_sim --inline-logs
```
