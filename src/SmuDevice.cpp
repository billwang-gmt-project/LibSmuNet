#include "SmuDevice.h"
#include <libsmu/libsmu.hpp>
#include <msclr/marshal_cppstd.h>

using namespace System;

namespace LibSmuNet {

    SmuDevice::SmuDevice(smu::Device* native)
        : _native(native)
    {
        if (!native)
            throw gcnew ArgumentNullException("native");
    }

    // ── Device info ────────────────────────────────────────

    String^ SmuDevice::Label::get()
    {
        auto info = _native->info();
        if (!info || !info->label) return "";
        return gcnew String(info->label);
    }

    String^ SmuDevice::HardwareVersion::get()
    {
        return gcnew String(_native->m_hwver.c_str());
    }

    String^ SmuDevice::FirmwareVersion::get()
    {
        return gcnew String(_native->m_fwver.c_str());
    }

    String^ SmuDevice::Serial::get()
    {
        return gcnew String(_native->m_serial.c_str());
    }

    int SmuDevice::ChannelCount::get()
    {
        auto info = _native->info();
        return info ? static_cast<int>(info->channel_count) : 0;
    }

    int SmuDevice::DefaultRate::get()
    {
        return _native->get_default_rate();
    }

    int SmuDevice::Overcurrent::get()
    {
        return _native->m_overcurrent;
    }

    // ── Channel control ────────────────────────────────────

    void SmuDevice::SetMode(int channel, ChannelMode mode)
    {
        int ret = _native->set_mode(
            static_cast<unsigned>(channel),
            static_cast<unsigned>(mode));
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("set_mode failed: channel={0}, mode={1}, ret={2}",
                    channel, mode.ToString(), ret));
    }

    ChannelMode SmuDevice::GetMode(int channel)
    {
        int mode = _native->get_mode(static_cast<unsigned>(channel));
        return static_cast<ChannelMode>(mode);
    }

    SmuSignal^ SmuDevice::GetSignal(int channel, int signal)
    {
        auto* sig = _native->signal(
            static_cast<unsigned>(channel),
            static_cast<unsigned>(signal));
        if (!sig)
            throw gcnew ArgumentException(
                String::Format("No signal at channel={0}, signal={1}",
                    channel, signal));
        return gcnew SmuSignal(sig);
    }

    // ── Data I/O ───────────────────────────────────────────

    array<SmuSample>^ SmuDevice::Read(int count, int timeoutMs)
    {
        std::vector<std::array<float, 4>> buf;
        ssize_t n = _native->read(buf, static_cast<size_t>(count), timeoutMs);
        if (n < 0)
            throw gcnew InvalidOperationException(
                String::Format("Device read failed: ret={0}", static_cast<int>(n)));

        auto result = gcnew array<SmuSample>(static_cast<int>(buf.size()));
        for (int i = 0; i < result->Length; i++)
        {
            SmuSample s;
            s.VoltageA = buf[i][0];
            s.CurrentA = buf[i][1];
            s.VoltageB = buf[i][2];
            s.CurrentB = buf[i][3];
            result[i] = s;
        }
        return result;
    }

    void SmuDevice::Write(array<float>^ data, int channel, bool cyclic)
    {
        if (data == nullptr)
            throw gcnew ArgumentNullException("data");

        std::vector<float> buf(data->Length);
        for (int i = 0; i < data->Length; i++)
            buf[i] = data[i];

        int ret = _native->write(buf, static_cast<unsigned>(channel), cyclic);
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("Device write failed: channel={0}, ret={1}",
                    channel, ret));
    }

    void SmuDevice::Flush(int channel, bool read)
    {
        _native->flush(channel, read);
    }

    // ── Misc ───────────────────────────────────────────────

    void SmuDevice::SetLed(SmuLed led)
    {
        _native->set_led(static_cast<unsigned>(led));
    }

    void SmuDevice::SetSerial(String^ serial)
    {
        std::string s = msclr::interop::marshal_as<std::string>(serial);
        _native->set_serial(s);
    }

    void SmuDevice::ReadCalibration()
    {
        int ret = _native->read_calibration();
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("read_calibration failed: ret={0}", ret));
    }

    void SmuDevice::WriteCalibration(String^ filePath)
    {
        std::string path = msclr::interop::marshal_as<std::string>(filePath);
        int ret = _native->write_calibration(path.c_str());
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("write_calibration failed: ret={0}", ret));
    }

    array<int>^ SmuDevice::GetFirmwareVersionSemantic()
    {
        std::array<unsigned, 3> components;
        int ret = _native->fwver_sem(components);
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("fwver_sem failed: ret={0}", ret));

        auto result = gcnew array<int>(3);
        result[0] = static_cast<int>(components[0]);
        result[1] = static_cast<int>(components[1]);
        result[2] = static_cast<int>(components[2]);
        return result;
    }
}
