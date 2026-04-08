/// @file smu_capi.cpp
/// @brief Plain C wrapper over libsmu C++ API.
/// Compiled with MSVC, linked against pre-built libsmu.dll.

#define SMU_CAPI_EXPORTS
#include "smu_capi.h"
#include <libsmu/libsmu.hpp>

#include <cstring>
#include <vector>
#include <array>
#include <set>

// ── Helper: get Device* by index from std::set ──
static smu::Device* get_device(smu::Session* session, int index)
{
    if (!session || index < 0)
        return nullptr;

    auto& devices = session->m_devices;
    if (index >= (int)devices.size())
        return nullptr;

    auto it = devices.begin();
    std::advance(it, index);
    return *it;
}

// ── Session lifecycle ──

smu_session_t smu_create(void)
{
    try {
        return static_cast<smu_session_t>(new smu::Session());
    } catch (...) {
        return nullptr;
    }
}

void smu_destroy(smu_session_t s)
{
    auto* session = static_cast<smu::Session*>(s);
    if (session) {
        try { session->end(); } catch (...) {}
        delete session;
    }
}

// ── Device management ──

int smu_scan_and_add_all(smu_session_t s)
{
    auto* session = static_cast<smu::Session*>(s);
    if (!session) return -1;

    try {
        session->scan();
        int ret = session->add_all();
        if (ret < 0) return ret;
        return (int)session->m_devices.size();
    } catch (...) {
        return -1;
    }
}

int smu_device_count(smu_session_t s)
{
    auto* session = static_cast<smu::Session*>(s);
    if (!session) return 0;
    return (int)session->m_devices.size();
}

int smu_get_device_info(smu_session_t s, int dev_index,
                        struct smu_device_info* out_info)
{
    if (!out_info) return -1;
    memset(out_info, 0, sizeof(*out_info));

    auto* dev = get_device(static_cast<smu::Session*>(s), dev_index);
    if (!dev) return -1;

    strncpy(out_info->serial, dev->m_serial.c_str(), sizeof(out_info->serial) - 1);
    strncpy(out_info->fw_version, dev->m_fwver.c_str(), sizeof(out_info->fw_version) - 1);
    strncpy(out_info->hw_version, dev->m_hwver.c_str(), sizeof(out_info->hw_version) - 1);

    auto* info = dev->info();
    out_info->channel_count = info ? (int)info->channel_count : 2;
    out_info->default_rate = dev->get_default_rate();

    return 0;
}

// ── Channel control ──

int smu_set_mode(smu_session_t s, int dev_index, int channel, int mode)
{
    auto* dev = get_device(static_cast<smu::Session*>(s), dev_index);
    if (!dev) return -1;

    try {
        return dev->set_mode((unsigned)channel, (unsigned)mode);
    } catch (...) {
        return -1;
    }
}

int smu_get_mode(smu_session_t s, int dev_index, int channel)
{
    auto* dev = get_device(static_cast<smu::Session*>(s), dev_index);
    if (!dev) return -1;

    try {
        return dev->get_mode((unsigned)channel);
    } catch (...) {
        return -1;
    }
}

// ── Sampling ──

int smu_configure(smu_session_t s, uint32_t sample_rate)
{
    auto* session = static_cast<smu::Session*>(s);
    if (!session) return -1;

    try {
        return session->configure(sample_rate);
    } catch (...) {
        return -1;
    }
}

int smu_start(smu_session_t s, uint64_t sample_count)
{
    auto* session = static_cast<smu::Session*>(s);
    if (!session) return -1;

    try {
        return session->start(sample_count);
    } catch (...) {
        return -1;
    }
}

int smu_read(smu_session_t s, int dev_index,
             struct smu_sample* out_buf, int count, int timeout_ms)
{
    if (!out_buf || count <= 0) return -1;

    auto* dev = get_device(static_cast<smu::Session*>(s), dev_index);
    if (!dev) return -1;

    try {
        std::vector<std::array<float, 4>> buf;
        ssize_t n = dev->read(buf, (size_t)count, timeout_ms);
        if (n < 0) return (int)n;

        int actual = (int)buf.size();
        for (int i = 0; i < actual; i++) {
            out_buf[i].voltage_a = buf[i][0];
            out_buf[i].current_a = buf[i][1];
            out_buf[i].voltage_b = buf[i][2];
            out_buf[i].current_b = buf[i][3];
        }
        return actual;
    } catch (...) {
        return -1;
    }
}

int smu_cancel(smu_session_t s)
{
    auto* session = static_cast<smu::Session*>(s);
    if (!session) return -1;

    try {
        return session->cancel();
    } catch (...) {
        return -1;
    }
}

int smu_end(smu_session_t s)
{
    auto* session = static_cast<smu::Session*>(s);
    if (!session) return -1;

    try {
        return session->end();
    } catch (...) {
        return -1;
    }
}

void smu_flush(smu_session_t s)
{
    auto* session = static_cast<smu::Session*>(s);
    if (session) {
        try { session->flush(); } catch (...) {}
    }
}

// ── Source output ──

int smu_write_constant(smu_session_t s, int dev_index,
                       int channel, int signal_index,
                       float value, int samples, int cyclic)
{
    auto* dev = get_device(static_cast<smu::Session*>(s), dev_index);
    if (!dev) return -1;

    try {
        auto* sig = dev->signal((unsigned)channel, (unsigned)signal_index);
        if (!sig) return -1;

        std::vector<float> buf;
        sig->constant(buf, (uint64_t)samples, value);
        return dev->write(buf, (unsigned)channel, cyclic != 0);
    } catch (...) {
        return -1;
    }
}

int smu_write_sine(smu_session_t s, int dev_index,
                   int channel, int signal_index,
                   float midpoint, float peak,
                   double period, double phase,
                   int samples, int cyclic)
{
    auto* dev = get_device(static_cast<smu::Session*>(s), dev_index);
    if (!dev) return -1;

    try {
        auto* sig = dev->signal((unsigned)channel, (unsigned)signal_index);
        if (!sig) return -1;

        std::vector<float> buf;
        sig->sine(buf, (uint64_t)samples, midpoint, peak, period, phase);
        return dev->write(buf, (unsigned)channel, cyclic != 0);
    } catch (...) {
        return -1;
    }
}

int smu_write_square(smu_session_t s, int dev_index,
                     int channel, int signal_index,
                     float midpoint, float peak,
                     double period, double phase, double duty,
                     int samples, int cyclic)
{
    auto* dev = get_device(static_cast<smu::Session*>(s), dev_index);
    if (!dev) return -1;

    try {
        auto* sig = dev->signal((unsigned)channel, (unsigned)signal_index);
        if (!sig) return -1;

        std::vector<float> buf;
        sig->square(buf, (uint64_t)samples, midpoint, peak, period, phase, duty);
        return dev->write(buf, (unsigned)channel, cyclic != 0);
    } catch (...) {
        return -1;
    }
}

int smu_write_raw(smu_session_t s, int dev_index,
                  int channel, const float* data, int count, int cyclic)
{
    if (!data || count <= 0) return -1;

    auto* dev = get_device(static_cast<smu::Session*>(s), dev_index);
    if (!dev) return -1;

    try {
        std::vector<float> buf(data, data + count);
        return dev->write(buf, (unsigned)channel, cyclic != 0);
    } catch (...) {
        return -1;
    }
}

// ── LED ──

int smu_set_led(smu_session_t s, int dev_index, int led)
{
    auto* dev = get_device(static_cast<smu::Session*>(s), dev_index);
    if (!dev) return -1;

    try {
        return dev->set_led((unsigned)led);
    } catch (...) {
        return -1;
    }
}
