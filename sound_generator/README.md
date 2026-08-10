# Minimal sine-wave generator

这是一个最小的实时声音发生器。程序以 48 kHz 采样率生成 440 Hz、幅度为 0.15 的正弦波，并通过 miniaudio 将立体声浮点采样发送到系统默认输出设备。

> 播放前请先降低系统音量。程序会持续输出测试音，直到按下 Enter 或 `Ctrl+C`。

## Windows 构建

需要 CMake 3.22 或更高版本，以及带有“使用 C++ 的桌面开发”组件的 Visual Studio 2022：

```powershell
cmake -S sound_generator -B build/sound_generator -A x64
cmake --build build/sound_generator --config Release
```

首次配置时，CMake 会从 GitHub 下载固定版本的 miniaudio。

运行：

```powershell
.\build\sound_generator\Release\sound_generator.exe
```

## Linux/macOS 构建

```sh
cmake -S sound_generator -B build/sound_generator -DCMAKE_BUILD_TYPE=Release
cmake --build build/sound_generator
./build/sound_generator/sound_generator
```

## 工作原理

miniaudio 的音频线程周期性调用 `audioCallback()`。回调为每一帧计算一个正弦采样：

```text
sample = amplitude * sin(phase)
phase += 2 * pi * frequency / sampleRate
```

同一个采样被写入左右声道。回调不分配内存、不加锁，也不进行文件或控制台 I/O。

