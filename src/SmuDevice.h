#pragma once
#include "Enums.h"
#include "SmuSignal.h"

namespace smu { class Device; }

namespace LibSmuNet {

    /// <summary>
    /// One sample from the M1K: voltage and current for both channels.
    /// </summary>
    public value struct SmuSample {
        /// <summary>Channel A voltage (V)</summary>
        float VoltageA;
        /// <summary>Channel A current (A)</summary>
        float CurrentA;
        /// <summary>Channel B voltage (V)</summary>
        float VoltageB;
        /// <summary>Channel B current (A)</summary>
        float CurrentB;
    };

    /// <summary>
    /// Managed wrapper for smu::Device — represents one ADALM1000 (M1K) unit.
    /// Does NOT own the native pointer (owned by Session).
    /// </summary>
    public ref class SmuDevice {
    internal:
        SmuDevice(smu::Device* native);

    public:
        // ── Device info ────────────────────────────────────
        /// <summary>Device label (e.g. "ADALM1000")</summary>
        property System::String^ Label { System::String^ get(); }

        /// <summary>Hardware version string</summary>
        property System::String^ HardwareVersion { System::String^ get(); }

        /// <summary>Firmware version string</summary>
        property System::String^ FirmwareVersion { System::String^ get(); }

        /// <summary>Serial number</summary>
        property System::String^ Serial { System::String^ get(); }

        /// <summary>Number of channels (typically 2: A and B)</summary>
        property int ChannelCount { int get(); }

        /// <summary>Default sample rate (Hz)</summary>
        property int DefaultRate { int get(); }

        /// <summary>Overcurrent status (non-zero = overcurrent detected)</summary>
        property int Overcurrent { int get(); }

        // ── Channel control ────────────────────────────────

        /// <summary>Set channel mode (HiZ / SVMI / SIMV)</summary>
        /// <param name="channel">0 = Channel A, 1 = Channel B</param>
        void SetMode(int channel, ChannelMode mode);

        /// <summary>Get current channel mode</summary>
        ChannelMode GetMode(int channel);

        /// <summary>Get signal object for waveform generation</summary>
        /// <param name="channel">0 = A, 1 = B</param>
        /// <param name="signal">0 = voltage, 1 = current</param>
        SmuSignal^ GetSignal(int channel, int signal);

        // ── Data I/O ───────────────────────────────────────

        /// <summary>
        /// Read samples from device.
        /// Each SmuSample contains [V_A, I_A, V_B, I_B].
        /// </summary>
        /// <param name="count">Number of samples to read</param>
        /// <param name="timeoutMs">Timeout in ms (0 = non-blocking, -1 = infinite)</param>
        /// <returns>Array of samples actually read</returns>
        array<SmuSample>^ Read(int count, int timeoutMs);

        /// <summary>
        /// Write waveform data to a channel.
        /// Use SmuSignal methods to generate the buffer.
        /// </summary>
        /// <param name="data">Waveform float buffer</param>
        /// <param name="channel">0 = A, 1 = B</param>
        /// <param name="cyclic">true = repeat waveform continuously</param>
        void Write(array<float>^ data, int channel, bool cyclic);

        /// <summary>Flush read/write queues for a channel</summary>
        void Flush(int channel, bool read);

        // ── Misc ───────────────────────────────────────────

        /// <summary>Set LED state</summary>
        void SetLed(SmuLed led);

        /// <summary>Set serial number (empty = auto-generate)</summary>
        void SetSerial(System::String^ serial);

        /// <summary>Read calibration data from device</summary>
        void ReadCalibration();

        /// <summary>Write calibration file to device</summary>
        void WriteCalibration(System::String^ filePath);

        /// <summary>Get firmware version as semantic [major, minor, patch]</summary>
        array<int>^ GetFirmwareVersionSemantic();

    private:
        smu::Device* _native;
    };
}
