#ifndef HIDAPI_MADLIONS_BACKEND_HPP
#define HIDAPI_MADLIONS_BACKEND_HPP

#include "MadLionsHE.hpp"
#include <hidapi.h>
#include <stdexcept>
#include <string>
#include <vector>

namespace MadLions {

class HidApiDevice : public IMadLionsHID {
public:
    /// Construct by opening the first MadLions analog interface.
    /// Throws std::runtime_error if no device is found or opening fails.
    HidApiDevice()
    {
        // 1. Enumerate all HID devices
        hid_device_info* devs = hid_enumerate(0x373b, 0x0);
        if (!devs) {
            throw std::runtime_error("No HID devices found with VID 0x373b");
        }

        std::string targetPath;
        for (hid_device_info* d = devs; d != nullptr; d = d->next) {
            // Check if this device has the analog collection
            if (d->usage_page == 0xFF60 && d->usage == 0x61) {
                targetPath = d->path;
                break;
            }
        }
        hid_free_enumeration(devs);

        if (targetPath.empty()) {
            throw std::runtime_error("No analog interface found (usagePage 0xFF60, usage 0x61)");
        }

        // 2. Open the device by path
        m_handle = hid_open_path(targetPath.c_str());
        if (!m_handle) {
            throw std::runtime_error("Failed to open device at path: " + targetPath);
        }

        // 3. Retrieve VID/PID (already known, but consistent)
        hid_device_info* info = hid_get_device_info(m_handle);
        if (info) {
            m_vendorId = info->vendor_id;
            m_productId = info->product_id;
        } else {
            m_vendorId = 0x373b;
            m_productId = 0x0;   // placeholder
        }
    }

    ~HidApiDevice() override {
        close();
    }

    bool open() override {
        // Already opened by constructor
        return (m_handle != nullptr);
    }

    void close() override {
        if (m_handle) {
            hid_close(m_handle);
            m_handle = nullptr;
        }
    }

    int write(const uint8_t* data, size_t length) override {
        if (!m_handle) return -1;
        return hid_write(m_handle, data, length);
    }

    int read(uint8_t* buffer, size_t length, int timeoutMs = -1) override {
        if (!m_handle) return -1;
        return hid_read_timeout(m_handle, buffer, length, timeoutMs);
    }

    uint16_t vendorId() const override { return m_vendorId; }
    uint16_t productId() const override { return m_productId; }

private:
    hid_device* m_handle = nullptr;
    uint16_t m_vendorId = 0;
    uint16_t m_productId = 0;
};

} // namespace MadLions

#endif