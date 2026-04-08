#include "SmuSignal.h"
#include <libsmu/libsmu.hpp>
#include <msclr/marshal_cppstd.h>

using namespace System;

namespace LibSmuNet {

    SmuSignal::SmuSignal(smu::Signal* native)
        : _native(native)
    {
        if (!native)
            throw gcnew ArgumentNullException("native");
    }

    String^ SmuSignal::Label::get()
    {
        auto info = _native->info();
        if (!info || !info->label) return "";
        return gcnew String(info->label);
    }

    double SmuSignal::MinValue::get()
    {
        auto info = _native->info();
        return info ? info->min : 0.0;
    }

    double SmuSignal::MaxValue::get()
    {
        auto info = _native->info();
        return info ? info->max : 0.0;
    }

    double SmuSignal::Resolution::get()
    {
        auto info = _native->info();
        return info ? info->resolution : 0.0;
    }

    // ── Helper: copy std::vector<float> → managed array<float>^ ──
    static array<float>^ VectorToArray(const std::vector<float>& vec)
    {
        auto arr = gcnew array<float>(static_cast<int>(vec.size()));
        for (int i = 0; i < arr->Length; i++)
            arr[i] = vec[i];
        return arr;
    }

    array<float>^ SmuSignal::Constant(int samples, float value)
    {
        std::vector<float> buf;
        _native->constant(buf, static_cast<uint64_t>(samples), value);
        return VectorToArray(buf);
    }

    array<float>^ SmuSignal::Square(int samples, float midpoint, float peak,
        double period, double phase, double duty)
    {
        std::vector<float> buf;
        _native->square(buf, static_cast<uint64_t>(samples),
            midpoint, peak, period, phase, duty);
        return VectorToArray(buf);
    }

    array<float>^ SmuSignal::Sawtooth(int samples, float midpoint, float peak,
        double period, double phase)
    {
        std::vector<float> buf;
        _native->sawtooth(buf, static_cast<uint64_t>(samples),
            midpoint, peak, period, phase);
        return VectorToArray(buf);
    }

    array<float>^ SmuSignal::Stairstep(int samples, float midpoint, float peak,
        double period, double phase)
    {
        std::vector<float> buf;
        _native->stairstep(buf, static_cast<uint64_t>(samples),
            midpoint, peak, period, phase);
        return VectorToArray(buf);
    }

    array<float>^ SmuSignal::Sine(int samples, float midpoint, float peak,
        double period, double phase)
    {
        std::vector<float> buf;
        _native->sine(buf, static_cast<uint64_t>(samples),
            midpoint, peak, period, phase);
        return VectorToArray(buf);
    }

    array<float>^ SmuSignal::Triangle(int samples, float midpoint, float peak,
        double period, double phase)
    {
        std::vector<float> buf;
        _native->triangle(buf, static_cast<uint64_t>(samples),
            midpoint, peak, period, phase);
        return VectorToArray(buf);
    }
}
