#pragma once
#include "Enums.h"

// Forward declare native type
namespace smu { class Signal; }

namespace LibSmuNet {

    /// <summary>
    /// Managed wrapper for smu::Signal — waveform generation for a channel.
    /// Does NOT own the native pointer (owned by Device).
    /// </summary>
    public ref class SmuSignal {
    internal:
        SmuSignal(smu::Signal* native);

    public:
        /// <summary>Signal label (e.g. "Voltage", "Current")</summary>
        property System::String^ Label { System::String^ get(); }

        /// <summary>Minimum output value</summary>
        property double MinValue { double get(); }

        /// <summary>Maximum output value</summary>
        property double MaxValue { double get(); }

        /// <summary>Output resolution</summary>
        property double Resolution { double get(); }

        // ── Waveform generators ────────────────────────────
        // Each returns a float[] buffer ready for Device.Write()

        /// <summary>Generate constant value waveform</summary>
        array<float>^ Constant(int samples, float value);

        /// <summary>Generate square wave</summary>
        array<float>^ Square(int samples, float midpoint, float peak,
            double period, double phase, double duty);

        /// <summary>Generate sawtooth wave</summary>
        array<float>^ Sawtooth(int samples, float midpoint, float peak,
            double period, double phase);

        /// <summary>Generate stairstep wave</summary>
        array<float>^ Stairstep(int samples, float midpoint, float peak,
            double period, double phase);

        /// <summary>Generate sine wave</summary>
        array<float>^ Sine(int samples, float midpoint, float peak,
            double period, double phase);

        /// <summary>Generate triangle wave</summary>
        array<float>^ Triangle(int samples, float midpoint, float peak,
            double period, double phase);

    private:
        smu::Signal* _native;
    };
}
