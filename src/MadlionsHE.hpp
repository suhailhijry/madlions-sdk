#ifndef MADLIONS_HE_HPP
#define MADLIONS_HE_HPP

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>

namespace MadLions {

// ===================== HID Key Codes =====================
// These cover every key that appears on the MadLions HE matrix.
constexpr uint16_t KEY_NONE           = 0x0000;
constexpr uint16_t KEY_A              = 0x04;
constexpr uint16_t KEY_B              = 0x05;
constexpr uint16_t KEY_C              = 0x06;
constexpr uint16_t KEY_D              = 0x07;
constexpr uint16_t KEY_E              = 0x08;
constexpr uint16_t KEY_F              = 0x09;
constexpr uint16_t KEY_G              = 0x0A;
constexpr uint16_t KEY_H              = 0x0B;
constexpr uint16_t KEY_I              = 0x0C;
constexpr uint16_t KEY_J              = 0x0D;
constexpr uint16_t KEY_K              = 0x0E;
constexpr uint16_t KEY_L              = 0x0F;
constexpr uint16_t KEY_M              = 0x10;
constexpr uint16_t KEY_N              = 0x11;
constexpr uint16_t KEY_O              = 0x12;
constexpr uint16_t KEY_P              = 0x13;
constexpr uint16_t KEY_Q              = 0x14;
constexpr uint16_t KEY_R              = 0x15;
constexpr uint16_t KEY_S              = 0x16;
constexpr uint16_t KEY_T              = 0x17;
constexpr uint16_t KEY_U              = 0x18;
constexpr uint16_t KEY_V              = 0x19;
constexpr uint16_t KEY_W              = 0x1A;
constexpr uint16_t KEY_X              = 0x1B;
constexpr uint16_t KEY_Y              = 0x1C;
constexpr uint16_t KEY_Z              = 0x1D;
constexpr uint16_t KEY_1              = 0x1E;
constexpr uint16_t KEY_2              = 0x1F;
constexpr uint16_t KEY_3              = 0x20;
constexpr uint16_t KEY_4              = 0x21;
constexpr uint16_t KEY_5              = 0x22;
constexpr uint16_t KEY_6              = 0x23;
constexpr uint16_t KEY_7              = 0x24;
constexpr uint16_t KEY_8              = 0x25;
constexpr uint16_t KEY_9              = 0x26;
constexpr uint16_t KEY_0              = 0x27;
constexpr uint16_t KEY_ENTER          = 0x28;
constexpr uint16_t KEY_ESCAPE         = 0x29;
constexpr uint16_t KEY_BACKSPACE      = 0x2A;
constexpr uint16_t KEY_TAB            = 0x2B;
constexpr uint16_t KEY_SPACE          = 0x2C;
constexpr uint16_t KEY_MINUS          = 0x2D;
constexpr uint16_t KEY_EQUALS         = 0x2E;
constexpr uint16_t KEY_BRACKET_LEFT   = 0x2F;
constexpr uint16_t KEY_BRACKET_RIGHT  = 0x30;
constexpr uint16_t KEY_BACKSLASH      = 0x31;
constexpr uint16_t KEY_SEMICOLON      = 0x33;
constexpr uint16_t KEY_QUOTE          = 0x34;
constexpr uint16_t KEY_BACKQUOTE      = 0x35;
constexpr uint16_t KEY_COMMA          = 0x36;
constexpr uint16_t KEY_PERIOD         = 0x37;
constexpr uint16_t KEY_SLASH          = 0x38;
constexpr uint16_t KEY_CAPS_LOCK      = 0x39;
constexpr uint16_t KEY_F1             = 0x3A;
constexpr uint16_t KEY_F2             = 0x3B;
constexpr uint16_t KEY_F3             = 0x3C;
constexpr uint16_t KEY_F4             = 0x3D;
constexpr uint16_t KEY_F5             = 0x3E;
constexpr uint16_t KEY_F6             = 0x3F;
constexpr uint16_t KEY_F7             = 0x40;
constexpr uint16_t KEY_F8             = 0x41;
constexpr uint16_t KEY_F9             = 0x42;
constexpr uint16_t KEY_F10            = 0x43;
constexpr uint16_t KEY_F11            = 0x44;
constexpr uint16_t KEY_F12            = 0x45;
constexpr uint16_t KEY_PRINT_SCREEN   = 0x46;
constexpr uint16_t KEY_SCROLL_LOCK    = 0x47;
constexpr uint16_t KEY_PAUSE          = 0x48;
constexpr uint16_t KEY_INSERT         = 0x49;
constexpr uint16_t KEY_HOME           = 0x4A;
constexpr uint16_t KEY_PAGE_UP        = 0x4B;
constexpr uint16_t KEY_DEL            = 0x4C;
constexpr uint16_t KEY_END            = 0x4D;
constexpr uint16_t KEY_PAGE_DOWN      = 0x4E;
constexpr uint16_t KEY_ARROW_RIGHT    = 0x4F;
constexpr uint16_t KEY_ARROW_LEFT     = 0x50;
constexpr uint16_t KEY_ARROW_DOWN     = 0x51;
constexpr uint16_t KEY_ARROW_UP       = 0x52;
constexpr uint16_t KEY_LCTRL          = 0xE0;
constexpr uint16_t KEY_LSHIFT         = 0xE1;
constexpr uint16_t KEY_LALT           = 0xE2;
constexpr uint16_t KEY_LMETA          = 0xE3;
constexpr uint16_t KEY_RCTRL          = 0xE4;
constexpr uint16_t KEY_RSHIFT         = 0xE5;
constexpr uint16_t KEY_RALT           = 0xE6;
constexpr uint16_t KEY_RMETA          = 0xE7;
constexpr uint16_t KEY_CTX            = 0x65;   // Context Menu
constexpr uint16_t KEY_FN             = 0x409;

// ===================== Keycode Name Utility =====================
inline const char* keycodeName(uint16_t code) {
    switch (code) {
        case KEY_NONE:          return "None";
        case KEY_A:             return "A";
        case KEY_B:             return "B";
        case KEY_C:             return "C";
        case KEY_D:             return "D";
        case KEY_E:             return "E";
        case KEY_F:             return "F";
        case KEY_G:             return "G";
        case KEY_H:             return "H";
        case KEY_I:             return "I";
        case KEY_J:             return "J";
        case KEY_K:             return "K";
        case KEY_L:             return "L";
        case KEY_M:             return "M";
        case KEY_N:             return "N";
        case KEY_O:             return "O";
        case KEY_P:             return "P";
        case KEY_Q:             return "Q";
        case KEY_R:             return "R";
        case KEY_S:             return "S";
        case KEY_T:             return "T";
        case KEY_U:             return "U";
        case KEY_V:             return "V";
        case KEY_W:             return "W";
        case KEY_X:             return "X";
        case KEY_Y:             return "Y";
        case KEY_Z:             return "Z";
        case KEY_1:             return "1";
        case KEY_2:             return "2";
        case KEY_3:             return "3";
        case KEY_4:             return "4";
        case KEY_5:             return "5";
        case KEY_6:             return "6";
        case KEY_7:             return "7";
        case KEY_8:             return "8";
        case KEY_9:             return "9";
        case KEY_0:             return "0";
        case KEY_ENTER:         return "Enter";
        case KEY_ESCAPE:        return "Escape";
        case KEY_BACKSPACE:     return "Backspace";
        case KEY_TAB:           return "Tab";
        case KEY_SPACE:         return "Space";
        case KEY_MINUS:         return "Minus";
        case KEY_EQUALS:        return "Equals";
        case KEY_BRACKET_LEFT:  return "BracketLeft";
        case KEY_BRACKET_RIGHT: return "BracketRight";
        case KEY_BACKSLASH:     return "Backslash";
        case KEY_SEMICOLON:     return "Semicolon";
        case KEY_QUOTE:         return "Quote";
        case KEY_BACKQUOTE:     return "Backquote";
        case KEY_COMMA:         return "Comma";
        case KEY_PERIOD:        return "Period";
        case KEY_SLASH:         return "Slash";
        case KEY_CAPS_LOCK:     return "CapsLock";
        case KEY_F1:            return "F1";
        case KEY_F2:            return "F2";
        case KEY_F3:            return "F3";
        case KEY_F4:            return "F4";
        case KEY_F5:            return "F5";
        case KEY_F6:            return "F6";
        case KEY_F7:            return "F7";
        case KEY_F8:            return "F8";
        case KEY_F9:            return "F9";
        case KEY_F10:           return "F10";
        case KEY_F11:           return "F11";
        case KEY_F12:           return "F12";
        case KEY_PRINT_SCREEN:  return "PrintScreen";
        case KEY_SCROLL_LOCK:   return "ScrollLock";
        case KEY_PAUSE:         return "Pause";
        case KEY_INSERT:        return "Insert";
        case KEY_HOME:          return "Home";
        case KEY_PAGE_UP:       return "PageUp";
        case KEY_DEL:           return "Delete";
        case KEY_END:           return "End";
        case KEY_PAGE_DOWN:     return "PageDown";
        case KEY_ARROW_RIGHT:   return "ArrowRight";
        case KEY_ARROW_LEFT:    return "ArrowLeft";
        case KEY_ARROW_DOWN:    return "ArrowDown";
        case KEY_ARROW_UP:      return "ArrowUp";
        case KEY_LCTRL:         return "LCtrl";
        case KEY_LSHIFT:        return "LShift";
        case KEY_LALT:          return "LAlt";
        case KEY_LMETA:         return "LMeta";
        case KEY_RCTRL:         return "RCtrl";
        case KEY_RSHIFT:        return "RShift";
        case KEY_RALT:          return "RAlt";
        case KEY_RMETA:         return "RMeta";
        case KEY_CTX:           return "CtxMenu";
        default:                return "Unknown";
    }
}

// ===================== Abstract HID Interface =====================
class IMadLionsHID {
public:
    virtual ~IMadLionsHID() = default;

    virtual bool open() = 0;
    virtual void close() = 0;

    // Write an output report. Return number of bytes written or -1 on error.
    virtual int write(const uint8_t* data, size_t length) = 0;

    // Read an input report. Return number of bytes read or -1 on error/timeout.
    // timeoutMs < 0 means wait forever.
    virtual int read(uint8_t* buffer, size_t length, int timeoutMs = -1) = 0;

    virtual uint16_t vendorId() const = 0;
    virtual uint16_t productId() const = 0;
};

// ===================== Main MadLions HE Class =====================
class MadLionsHE {
public:
    /// Callback type. Receives the current map of active keys (keycode -> analog value 0..1).
    using KeyCallback = std::function<void(const std::unordered_map<uint16_t, float>&)>;

    /// Construct with an already‑identified HID device.
    /// @param device A fully constructed IMadLionsHID implementation (ownership is taken).
    explicit MadLionsHE(std::unique_ptr<IMadLionsHID> device);

    ~MadLionsHE();

    // Non‑copyable, non‑movable (the device handle is unique).
    MadLionsHE(const MadLionsHE&) = delete;
    MadLionsHE& operator=(const MadLionsHE&) = delete;

    /// Returns true if this vendor/product pair is a supported MadLions keyboard.
    static bool isSupported(uint16_t vendorId, uint16_t productId);

    /// Start listening for analog reports.
    /// @param callback Will be called after each successful report with the full key state.
    /// @return true on success.
    bool start(KeyCallback callback);

    /// Stop listening and release resources.
    void stop();

    /// Process a single request/response cycle. Blocks until a report arrives or timeout.
    /// @param timeoutMs Maximum wait time for the report (in ms). -1 = infinite.
    /// @return true if a report was successfully processed.
    bool poll(int timeoutMs = 100);

    /// Return the current analog value for a key (0.0 .. 1.0) or 0.0 if not pressed.
    float getKeyValue(uint16_t keycode) const;

    /// Convenience: is a key pressed beyond a given threshold (default 50 %).
    bool isKeyPressed(uint16_t keycode, float threshold = 0.5f) const;

private:
    void sendRequest();
    bool processReport(const uint8_t* data, int length);

    std::unique_ptr<IMadLionsHID> m_device;

    // Chosen layout (depends on product ID)
    const std::vector<uint16_t>* m_layout = nullptr;   // points to one of the static layouts

    uint8_t m_offset = 0;                              // current scan offset (0..layout.size()-1)
    std::unordered_map<uint16_t, float> m_keyStates;   // current analog values
    KeyCallback m_callback;
    bool m_running = false;
};

// ===================== Static Key Layouts =====================

// MAD60HE (product IDs: 0x1053, 0x1055, 0x1056, 0x105D)
// 5 rows × 14 columns, 68 physical keys (NONE pads unused matrix positions)
inline const std::vector<uint16_t> MAD60HE_LAYOUT = {
    // Row 0
    KEY_ESCAPE, KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6, KEY_7,
    KEY_8, KEY_9, KEY_0, KEY_MINUS, KEY_EQUALS, KEY_BACKSPACE,
    // Row 1
    KEY_TAB, KEY_Q, KEY_W, KEY_E, KEY_R, KEY_T, KEY_Y, KEY_U,
    KEY_I, KEY_O, KEY_P, KEY_BRACKET_LEFT, KEY_BRACKET_RIGHT, KEY_BACKSLASH,
    // Row 2
    KEY_CAPS_LOCK, KEY_A, KEY_S, KEY_D, KEY_F, KEY_G, KEY_H, KEY_J,
    KEY_K, KEY_L, KEY_SEMICOLON, KEY_QUOTE, KEY_NONE, KEY_ENTER,
    // Row 3
    KEY_LSHIFT, KEY_NONE, KEY_Z, KEY_X, KEY_C, KEY_V, KEY_B, KEY_N,
    KEY_M, KEY_COMMA, KEY_PERIOD, KEY_SLASH, KEY_NONE, KEY_RSHIFT,
    // Row 4
    KEY_LCTRL, KEY_LMETA, KEY_LALT, KEY_NONE, KEY_NONE, KEY_NONE,
    KEY_SPACE, KEY_NONE, KEY_NONE, KEY_RMETA, KEY_RALT, KEY_CTX,
    KEY_RCTRL, KEY_FN
};

// MAD68HE / MAD68R (product IDs: 0x1058, 0x1059, 0x105A, 0x105C, 0x10A7)
// 5 rows × variable columns, 72 keys
inline const std::vector<uint16_t> MAD68HE_LAYOUT = {
    // Row 0 (14 keys)
    KEY_ESCAPE, KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6, KEY_7,
    KEY_8, KEY_9, KEY_0, KEY_MINUS, KEY_EQUALS, KEY_BACKSPACE, KEY_INSERT,
    // Row 1 (14 keys)
    KEY_TAB, KEY_Q, KEY_W, KEY_E, KEY_R, KEY_T, KEY_Y, KEY_U,
    KEY_I, KEY_O, KEY_P, KEY_BRACKET_LEFT, KEY_BRACKET_RIGHT, KEY_BACKSLASH, KEY_DEL,
    // Row 2 (14 keys)
    KEY_CAPS_LOCK, KEY_A, KEY_S, KEY_D, KEY_F, KEY_G, KEY_H, KEY_J,
    KEY_K, KEY_L, KEY_SEMICOLON, KEY_QUOTE, KEY_NONE, KEY_ENTER, KEY_PAGE_UP,
    // Row 3 (15 keys)
    KEY_LSHIFT, KEY_NONE, KEY_Z, KEY_X, KEY_C, KEY_V, KEY_B, KEY_N,
    KEY_M, KEY_COMMA, KEY_PERIOD, KEY_SLASH, KEY_RSHIFT, KEY_ARROW_UP, KEY_PAGE_DOWN,
    // Row 4 (15 keys)
    KEY_LCTRL, KEY_LMETA, KEY_LALT, KEY_NONE, KEY_NONE, KEY_NONE,
    KEY_SPACE, KEY_NONE, KEY_NONE, KEY_RALT, KEY_FN, KEY_RCTRL,
    KEY_ARROW_LEFT, KEY_ARROW_DOWN, KEY_ARROW_RIGHT
};

// ===================== Implementation =====================

inline MadLionsHE::MadLionsHE(std::unique_ptr<IMadLionsHID> device)
    : m_device(std::move(device))
{
    // Select the appropriate layout based on product ID
    auto pid = m_device->productId();
    if (pid == 0x1053 || pid == 0x1054 || pid == 0x1055 || pid == 0x1056 || pid == 0x105D) {
        m_layout = &MAD60HE_LAYOUT;
    } else {
        m_layout = &MAD68HE_LAYOUT;   // 0x1058, 0x1059, 0x105A, 0x105C, 0x10A7
    }
}

inline MadLionsHE::~MadLionsHE() {
    stop();
}

inline bool MadLionsHE::isSupported(uint16_t vendorId, uint16_t productId) {
    if (vendorId != 0x373b) return false;
    switch (productId) {
        case 0x1053: case 0x1054: case 0x1055: case 0x1056: case 0x105D:
        case 0x1058: case 0x1059: case 0x105A: case 0x105C: case 0x10A7:
            return true;
        default: return false;
    }
}

inline bool MadLionsHE::start(KeyCallback callback) {
    if (m_running) stop();
    if (!m_device->open()) return false;

    m_callback = std::move(callback);
    m_offset = 0;
    m_keyStates.clear();

    // INIT packet (33 bytes: report ID 0 + 32-byte payload)
    // Payload structure (from JS): [0x02,0x96,0x1C, 0x00,0x00,0x00, offset, 0x04, 0x00...]
    uint8_t init[33] = {
        0x00, 0x02, 0x96, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x04,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        // 0x00
    };
    if (m_device->write(init, sizeof(init)) != sizeof(init)) {
        m_device->close();
        return false;
    }

    // Read the device's immediate response (first 4 keys at offset 0)
    uint8_t firstResponse[33];
    int len = m_device->read(firstResponse, sizeof(firstResponse), 5000);
    if (len < 27) {
        m_device->close();
        return false;
    }

    // Process the first data batch
    if (!processReport(firstResponse, len)) {
        m_device->close();
        return false;
    }

    // Request the next batch (offset is now 4)
    sendRequest();

    m_running = true;
    return true;
}

inline void MadLionsHE::stop() {
    m_running = false;
    m_callback = nullptr;
    m_device->close();
}


inline bool MadLionsHE::poll(int timeoutMs) {
    if (!m_running) return false;

    // ---- 1. Read the response to the *previous* request ----
    uint8_t response[33];
    int len = m_device->read(response, sizeof(response), timeoutMs);
    if (len < 27) {
        // timeoutMs==0 means non-blocking: short read is just "no data yet"
        if (timeoutMs > 0) {
            stop();   // only disconnect on a blocking timeout
        }
        return false;
    }

    // ---- 2. Process the new data ----
    if (!processReport(response, len)) {
        return false;
    }

    // ---- 3. Immediately send the next offset request ----
    sendRequest();

    return true;
}

inline float MadLionsHE::getKeyValue(uint16_t keycode) const {
    auto it = m_keyStates.find(keycode);
    return (it != m_keyStates.end()) ? it->second : 0.0f;
}

inline bool MadLionsHE::isKeyPressed(uint16_t keycode, float threshold) const {
    return getKeyValue(keycode) >= threshold;
}

// ---- private methods ----

inline void MadLionsHE::sendRequest() {
    // Build a request packet with the current offset at payload byte 6
    uint8_t buf[33] = {0};
    buf[0] = 0x00;          // report ID
    buf[1] = 0x02;
    buf[2] = 0x96;
    buf[3] = 0x1C;
    buf[4] = 0x00;
    buf[5] = 0x00;
    buf[6] = 0x00;
    buf[7] = m_offset;      // offset (payload index 6)
    buf[8] = 0x04;          // constant magic byte (payload index 7)
    // bytes 9..32 remain zero
    m_device->write(buf, sizeof(buf));
}

inline bool MadLionsHE::processReport(const uint8_t* data, int length) {
    const uint8_t* payload = data;
    int payloadLen = length;
    int travelBaseOffset = 10;   // for 32‑byte reports

    // If report contains a leading report ID (33 bytes), skip it
    if (length == 33 && data[0] == 0x00) {
        payload = data + 1;
        payloadLen = 32;
        travelBaseOffset = 9;    // shift by one
    } else if (length < 27) {
        return false;
    }

    for (int i = 0; i < 4; ++i) {
        size_t index = static_cast<size_t>(m_offset) + i;
        if (index >= m_layout->size()) break;

        uint16_t keycode = (*m_layout)[index];
        if (keycode == KEY_NONE) continue;

        int byteOffset = travelBaseOffset + i * 5;
        if (byteOffset + 1 >= payloadLen) break;

        uint16_t rawTravel = (static_cast<uint16_t>(payload[byteOffset]) << 8)
                           | payload[byteOffset + 1];

        if (rawTravel == 0) {
            m_keyStates.erase(keycode);
        } else {
            float value = static_cast<float>(rawTravel) / 350.0f;
            if (value > 1.0f) value = 1.0f;
            m_keyStates[keycode] = value;
        }
    }

    m_offset = (m_offset + 4) % static_cast<uint8_t>(m_layout->size());

    if (m_callback) {
        m_callback(m_keyStates);
    }
    return true;
}


} // namespace MadLions

#endif // MADLIONS_HE_HPP