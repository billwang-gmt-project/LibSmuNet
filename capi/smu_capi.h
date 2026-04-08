/// @file smu_capi.h
/// @brief Plain C API wrapper for libsmu C++ — P/Invoke friendly.
/// Links against the pre-built libsmu.dll from Analog Devices installer.

#pragma once

#ifdef SMU_CAPI_EXPORTS
#define SMU_API __declspec(dllexport)
#else
#define SMU_API __declspec(dllimport)
#endif

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Opaque handle types
typedef void* smu_session_t;

/// Channel modes (matches libsmu Mode enum)
enum smu_mode {
    SMU_MODE_HI_Z = 0,    ///< High impedance (measure only)
    SMU_MODE_SVMI = 1,     ///< Source voltage, measure current
    SMU_MODE_SIMV = 2,     ///< Source current, measure voltage
};

/// Waveform source types
enum smu_waveform {
    SMU_WAVE_CONSTANT  = 0,
    SMU_WAVE_SQUARE    = 1,
    SMU_WAVE_SAWTOOTH  = 2,
    SMU_WAVE_STAIRSTEP = 3,
    SMU_WAVE_SINE      = 4,
    SMU_WAVE_TRIANGLE  = 5,
};

/// Device info (populated by smu_get_device_info)
struct smu_device_info {
    char serial[64];
    char fw_version[32];
    char hw_version[32];
    int  channel_count;
    int  default_rate;
};

/// One sample: [V_A, I_A, V_B, I_B]
struct smu_sample {
    float voltage_a;
    float current_a;
    float voltage_b;
    float current_b;
};

// ── Session lifecycle ──

/// Create a new session. Returns opaque handle.
SMU_API smu_session_t smu_create(void);

/// Destroy session (calls end() + delete).
SMU_API void smu_destroy(smu_session_t s);

// ── Device management ──

/// Scan + add all devices. Returns number of devices found.
SMU_API int smu_scan_and_add_all(smu_session_t s);

/// Get number of active devices.
SMU_API int smu_device_count(smu_session_t s);

/// Get device info for device at index. Returns 0 on success, -1 on error.
SMU_API int smu_get_device_info(smu_session_t s, int dev_index,
                                struct smu_device_info* out_info);

// ── Channel control ──

/// Set channel mode (0=A, 1=B). Returns 0 on success.
SMU_API int smu_set_mode(smu_session_t s, int dev_index,
                         int channel, int mode);

/// Get channel mode. Returns mode enum value, or -1 on error.
SMU_API int smu_get_mode(smu_session_t s, int dev_index, int channel);

// ── Sampling ──

/// Configure sample rate (0 = device default 100kHz). Returns 0 on success.
SMU_API int smu_configure(smu_session_t s, uint32_t sample_rate);

/// Start non-blocking capture (0 = continuous). Returns 0 on success.
SMU_API int smu_start(smu_session_t s, uint64_t sample_count);

/// Read samples from device. Returns number of samples actually read.
/// @param out_buf must point to array of at least `count` smu_sample.
SMU_API int smu_read(smu_session_t s, int dev_index,
                     struct smu_sample* out_buf, int count, int timeout_ms);

/// Cancel capture and wait. Returns 0 on success.
SMU_API int smu_cancel(smu_session_t s);

/// End session (power off). Returns 0 on success.
SMU_API int smu_end(smu_session_t s);

/// Flush all queues.
SMU_API void smu_flush(smu_session_t s);

// ── Source output ──

/// Write constant waveform to channel. Returns 0 on success.
SMU_API int smu_write_constant(smu_session_t s, int dev_index,
                               int channel, int signal_index,
                               float value, int samples, int cyclic);

/// Write sine waveform to channel. Returns 0 on success.
SMU_API int smu_write_sine(smu_session_t s, int dev_index,
                           int channel, int signal_index,
                           float midpoint, float peak,
                           double period, double phase,
                           int samples, int cyclic);

/// Write square waveform to channel. Returns 0 on success.
SMU_API int smu_write_square(smu_session_t s, int dev_index,
                             int channel, int signal_index,
                             float midpoint, float peak,
                             double period, double phase, double duty,
                             int samples, int cyclic);

/// Write raw float buffer to channel. Returns 0 on success.
SMU_API int smu_write_raw(smu_session_t s, int dev_index,
                          int channel, const float* data, int count, int cyclic);

// ── LED ──

/// Set device LED. Returns 0 on success.
SMU_API int smu_set_led(smu_session_t s, int dev_index, int led);

#ifdef __cplusplus
}
#endif
