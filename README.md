# LibSmuNet — C++/CLI Wrapper for libsmu

C++/CLI managed wrapper that exposes the [libsmu](https://github.com/analogdevicesinc/libsmu)
C++ API to .NET applications. Designed for controlling the **ADALM1000 (M1K)** Source Measurement Unit
from the GmtTestToolV2 WPF application.

## Architecture

```
GmtTestToolV2 (C# / WPF)
    │
    ├── ISmuService          ← C# interface (pure .NET)
    ├── SmuService           ← C# implementation (uses LibSmuNet types)
    │
    └── LibSmuNet.dll        ← C++/CLI mixed-mode assembly
         │
         ├── SmuSession      ← wraps smu::Session
         ├── SmuDevice       ← wraps smu::Device
         ├── SmuSignal       ← wraps smu::Signal
         └── ChannelMode     ← managed enum (HiZ/SVMI/SIMV)
              │
              └── libsmu.dll ← native C++ (Analog Devices)
                   └── libusb-1.0.dll
```

## Prerequisites

1. **Visual Studio 2022** with:
   - "Desktop development with C++" workload
   - "C++/CLI support for v143 build tools" individual component
2. **CMake** 3.20+
3. **vcpkg** with libsmu:

```bat
git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
cd C:\vcpkg && bootstrap-vcpkg.bat
vcpkg install libsmu:x64-windows libusb:x64-windows
```

## Build

```bat
build.bat
```

Or manually:

```bat
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64 ^
    -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build . --config Release
```

## Integration with GmtTestToolV2

After building, copy DLLs to `GmtTestToolV2/lib/native/` (done by `build.bat`).

Then build GmtTestToolV2 with the `HAS_LIBSMU` define:

```bat
cd ..\GmtTestToolV2
dotnet build -p:DefineConstants=HAS_LIBSMU
```

Without `HAS_LIBSMU`, `SmuService` compiles as a stub (all methods return defaults).

## C# Usage Example

```csharp
// DI registration (already in ServiceCollectionExtensions.cs)
services.AddSingleton<ISmuService, SmuService>();

// In a ViewModel
public class MyViewModel
{
    private readonly ISmuService _smu;

    public MyViewModel(ISmuService smu) { _smu = smu; }

    public async Task MeasureVoltageAsync()
    {
        // Connect to M1K
        int count = await _smu.ConnectAsync();
        if (count == 0) return;

        // Channel A: high impedance (measure only)
        await _smu.SetChannelModeAsync(0, SmuChannelMode.HiZ);

        // Channel B: source 2.5V, measure current
        await _smu.SetChannelModeAsync(1, SmuChannelMode.SVMI);
        await _smu.SourceConstantVoltageAsync(channel: 1, voltage: 2.5f);

        // Start capture at 100 kHz
        await _smu.StartCaptureAsync(sampleRate: 100000, sampleCount: 10000);

        // Read 1000 samples
        var samples = await _smu.ReadSamplesAsync(1000);
        foreach (var s in samples)
        {
            // s.VoltageA, s.CurrentA — Channel A readings
            // s.VoltageB, s.CurrentB — Channel B readings
        }

        // Cleanup
        await _smu.StopCaptureAsync();
        await _smu.DisconnectAsync();
    }

    public async Task SourceSineAsync()
    {
        await _smu.SetChannelModeAsync(0, SmuChannelMode.SVMI);

        // Sine wave: 2.5V midpoint, 2V peak-to-peak, 100 sample period
        await _smu.SourceSineWaveAsync(
            channel: 0,
            midpoint: 2.5f,
            peak: 1.0f,
            periodSamples: 100);
    }
}
```

## M1K Channel Capabilities

| Mode | Channel Output | Channel Measures |
|------|---------------|-----------------|
| **HiZ** | None (floating) | Voltage |
| **SVMI** | Voltage (0-5V) | Current (±200mA) |
| **SIMV** | Current (±200mA) | Voltage (0-5V) |

Default sample rate: 100 kHz. Each sample = `[V_A, I_A, V_B, I_B]`.
