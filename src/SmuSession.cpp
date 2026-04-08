#include "SmuSession.h"
#include <libsmu/libsmu.hpp>
#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::Collections::Generic;

namespace LibSmuNet {

    SmuSession::SmuSession()
        : _native(new smu::Session()),
          _devices(gcnew List<SmuDevice^>()),
          _disposed(false)
    {
    }

    SmuSession::~SmuSession()
    {
        if (!_disposed)
        {
            this->!SmuSession();
            _disposed = true;
        }
    }

    SmuSession::!SmuSession()
    {
        if (_native)
        {
            try { _native->end(); } catch (...) {}
            delete _native;
            _native = nullptr;
        }
        _devices->Clear();
    }

    void SmuSession::ThrowIfDisposed()
    {
        if (_disposed)
            throw gcnew ObjectDisposedException("SmuSession");
    }

    // ── Device management ──────────────────────────────────

    void SmuSession::RebuildDeviceList()
    {
        _devices->Clear();
        for (auto* dev : _native->m_devices)
        {
            _devices->Add(gcnew SmuDevice(dev));
        }
    }

    int SmuSession::Scan()
    {
        ThrowIfDisposed();
        int ret = _native->scan();
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("scan failed: ret={0}", ret));
        return ret;
    }

    int SmuSession::AddAll()
    {
        ThrowIfDisposed();
        int ret = _native->add_all();
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("add_all failed: ret={0}", ret));
        RebuildDeviceList();
        return static_cast<int>(_native->m_devices.size());
    }

    int SmuSession::ScanAndAddAll()
    {
        Scan();
        return AddAll();
    }

    IReadOnlyList<SmuDevice^>^ SmuSession::Devices::get()
    {
        ThrowIfDisposed();
        return _devices->AsReadOnly();
    }

    int SmuSession::AvailableDeviceCount::get()
    {
        ThrowIfDisposed();
        return static_cast<int>(_native->m_available_devices.size());
    }

    // ── Sampling control ───────────────────────────────────

    void SmuSession::Configure(unsigned int sampleRate)
    {
        ThrowIfDisposed();
        int ret = _native->configure(static_cast<uint32_t>(sampleRate));
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("configure failed: sampleRate={0}, ret={1}",
                    sampleRate, ret));
    }

    unsigned long long SmuSession::SampleRate::get()
    {
        ThrowIfDisposed();
        return _native->m_sample_rate;
    }

    void SmuSession::Run(unsigned long long samples)
    {
        ThrowIfDisposed();
        int ret = _native->run(static_cast<uint64_t>(samples));
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("run failed: samples={0}, ret={1}",
                    samples, ret));
    }

    void SmuSession::Start(unsigned long long samples)
    {
        ThrowIfDisposed();
        int ret = _native->start(static_cast<uint64_t>(samples));
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("start failed: samples={0}, ret={1}",
                    samples, ret));
    }

    void SmuSession::Cancel()
    {
        ThrowIfDisposed();
        int ret = _native->cancel();
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("cancel failed: ret={0}", ret));
    }

    bool SmuSession::IsCancelled::get()
    {
        ThrowIfDisposed();
        return _native->cancelled();
    }

    void SmuSession::End()
    {
        ThrowIfDisposed();
        int ret = _native->end();
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("end failed: ret={0}", ret));
    }

    void SmuSession::Flush()
    {
        ThrowIfDisposed();
        _native->flush();
    }

    // ── Firmware ───────────────────────────────────────────

    void SmuSession::FlashFirmware(String^ filePath)
    {
        ThrowIfDisposed();
        std::string path = msclr::interop::marshal_as<std::string>(filePath);
        int ret = _native->flash_firmware(path);
        if (ret < 0)
            throw gcnew InvalidOperationException(
                String::Format("flash_firmware failed: ret={0}", ret));
    }
}
