#pragma once
#include "Enums.h"
#include "SmuDevice.h"

namespace smu { class Session; }

namespace LibSmuNet {

    /// <summary>
    /// Managed wrapper for smu::Session — the top-level entry point for
    /// controlling ADALM1000 (M1K) devices via libsmu.
    ///
    /// Typical usage:
    ///   var session = new SmuSession();
    ///   session.ScanAndAddAll();
    ///   session.Configure(100000);
    ///   var dev = session.Devices[0];
    ///   dev.SetMode(0, ChannelMode.HiZ);
    ///   session.Start(1000);
    ///   var samples = dev.Read(1000, -1);
    ///   session.End();
    ///   session.Dispose();
    /// </summary>
    public ref class SmuSession : System::IDisposable {
    public:
        SmuSession();
        ~SmuSession();   // Dispose
        !SmuSession();   // Destructor

        // ── Device management ──────────────────────────────

        /// <summary>Scan for supported USB devices</summary>
        /// <returns>Number of devices found</returns>
        int Scan();

        /// <summary>Scan and add all discovered devices to the session</summary>
        /// <returns>Number of devices added</returns>
        int AddAll();

        /// <summary>Scan + AddAll in one call</summary>
        int ScanAndAddAll();

        /// <summary>List of active devices in this session</summary>
        property System::Collections::Generic::IReadOnlyList<SmuDevice^>^ Devices {
            System::Collections::Generic::IReadOnlyList<SmuDevice^>^ get();
        }

        /// <summary>Number of available (not yet added) devices found by Scan()</summary>
        property int AvailableDeviceCount { int get(); }

        // ── Sampling control ───────────────────────────────

        /// <summary>Configure sample rate for all devices</summary>
        /// <param name="sampleRate">Samples per second (0 = use device default 100 kHz)</param>
        void Configure(unsigned int sampleRate);

        /// <summary>Current sample rate (Hz)</summary>
        property unsigned long long SampleRate {
            unsigned long long get();
        }

        /// <summary>
        /// Run capture (blocking) — acquires the specified number of samples
        /// and returns only when all samples are captured.
        /// </summary>
        void Run(unsigned long long samples);

        /// <summary>
        /// Start capture (non-blocking) — begins acquisition in background.
        /// Use device.Read() to retrieve samples.
        /// Pass 0 for continuous streaming.
        /// </summary>
        void Start(unsigned long long samples);

        /// <summary>Cancel ongoing capture and wait for completion</summary>
        void Cancel();

        /// <summary>Check if capture was cancelled</summary>
        property bool IsCancelled { bool get(); }

        /// <summary>Finalize session — stops sampling, powers off devices</summary>
        void End();

        /// <summary>Flush all device read/write queues</summary>
        void Flush();

        // ── Firmware ───────────────────────────────────────

        /// <summary>Flash firmware file to all devices</summary>
        void FlashFirmware(System::String^ filePath);

    private:
        smu::Session* _native;
        System::Collections::Generic::List<SmuDevice^>^ _devices;
        bool _disposed;

        void ThrowIfDisposed();
        void RebuildDeviceList();
    };
}
