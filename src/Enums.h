#pragma once

namespace LibSmuNet {

    /// <summary>Channel operating mode</summary>
    public enum class ChannelMode {
        /// <summary>High impedance (measure only)</summary>
        HiZ = 0,
        /// <summary>Source voltage, measure current</summary>
        SVMI = 1,
        /// <summary>Source current, measure voltage</summary>
        SIMV = 2,
        /// <summary>HiZ split (Rev F+)</summary>
        HiZ_Split = 3,
        /// <summary>SVMI split (Rev F+)</summary>
        SVMI_Split = 4,
        /// <summary>SIMV split (Rev F+)</summary>
        SIMV_Split = 5,
    };

    /// <summary>Waveform source type</summary>
    public enum class WaveformType {
        Constant = 0,
        Square = 1,
        Sawtooth = 2,
        Stairstep = 3,
        Sine = 4,
        Triangle = 5,
    };

    /// <summary>LED control</summary>
    public enum class SmuLed {
        Red = 47,
        Green = 29,
        Blue = 28,
        All = 0,
    };
}
