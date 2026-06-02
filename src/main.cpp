#include "MadLionsHE.hpp"
#include "HidApiMadLionsBackend.hpp"
#include <RtMidi.h>
#include <iostream>
#include <unordered_set>
#include <map>
#include <array>
#include <string>
#include <algorithm>

// ---------- Key to MIDI note mapping ----------
std::map<uint16_t, uint8_t> keyToNote = {
    { MadLions::KEY_W,               60 },  // C3
    { MadLions::KEY_3,               61 },
    { MadLions::KEY_E,               62 },
    { MadLions::KEY_4,               63 },
    { MadLions::KEY_R,               64 },
    { MadLions::KEY_T,               65 },
    { MadLions::KEY_6,               66 },
    { MadLions::KEY_Y,               67 },
    { MadLions::KEY_7,               68 },
    { MadLions::KEY_U,               69 },
    { MadLions::KEY_8,               70 },
    { MadLions::KEY_I,               71 },
    { MadLions::KEY_O,               72 },
    { MadLions::KEY_0,               73 },
    { MadLions::KEY_P,               74 },
    { MadLions::KEY_MINUS,           75 },
    { MadLions::KEY_BRACKET_LEFT,    76 },
    // ... extend as needed
};

inline uint8_t floatToVelocity(float val) {
    if (val <= 0.1) return 0;
    int v = static_cast<int>(val * 127.0f);
    return static_cast<uint8_t>(std::min(127, std::max(0, v)));
}

int main() {
    try {
        // ----- Keyboard setup -----
        auto backend = std::make_unique<MadLions::HidApiDevice>();
        MadLions::MadLionsHE keyboard(std::move(backend));

        // ----- MIDI output -----
        RtMidiOut midiOut;

        // List all available output ports
        unsigned int nPorts = midiOut.getPortCount();
        if (nPorts == 0) {
            std::cerr << "No MIDI output ports found. Is loopMIDI running?\n";
            return 1;
        }

        std::cout << "Available MIDI output ports:\n";
        for (unsigned int i = 0; i < nPorts; ++i) {
            std::cout << i << ": " << midiOut.getPortName(i) << '\n';
        }

        // Find the port named "MadLions MIDI" (case-insensitive)
        const std::string target = "madlions midi";
        int portToOpen = -1;
        for (unsigned int i = 0; i < nPorts; ++i) {
            std::string name = midiOut.getPortName(i);
            // Convert to lowercase for comparison
            std::transform(name.begin(), name.end(), name.begin(), ::tolower);
            if (name.find(target) != std::string::npos) {
                portToOpen = i;
                break;
            }
        }

        if (portToOpen < 0) {
            std::cerr << "Could not find port '" << target << "'.\n"
                      << "Please create it in loopMIDI and restart this program.\n";
            return 1;
        }

        midiOut.openPort(portToOpen);
        std::cout << "Connected to '" << midiOut.getPortName(portToOpen) << "'\n";

        // ---- User‑configurable thresholds & velocity range ----
        const float MIN_THRESHOLD = 0.1f;   // ignore anything lighter
        const float MAX_THRESHOLD = 1.0f;   // velocity reaches maximum at 85 % press (adjust as needed)
        const int   VELOCITY_MIN  = 10;
        const int   VELOCITY_MAX  = 100;

        // ---- Helper: map analog value to velocity, clamping at thresholds ----
        auto analogToVelocity = [&](float rawValue) -> uint8_t {
            // Below minimum → treat as released (0)
            if (rawValue < MIN_THRESHOLD) return 0;

            // Above maximum → saturate to full velocity
            if (rawValue >= MAX_THRESHOLD) return static_cast<uint8_t>(VELOCITY_MAX);

            // Normalise within the active range [MIN, MAX] to [0,1]
            float range = MAX_THRESHOLD - MIN_THRESHOLD;
            float normalised = (rawValue - MIN_THRESHOLD) / range;

            // Scale to desired velocity range
            int v = VELOCITY_MIN + static_cast<int>(normalised * (VELOCITY_MAX - VELOCITY_MIN));
            return static_cast<uint8_t>(std::min(127, std::max(0, v)));
        };

        // ----- Keyboard callback -----
        std::unordered_set<uint16_t> activeNotes;

        keyboard.start([&](const std::unordered_map<uint16_t, float>& keys) {
            static std::unordered_set<uint16_t> seen;
            for (auto& [code, val] : keys) {
                if (val <= 0.1) {
                    continue;
                }
                    std::cout << "Keycode: 0x" << std::hex << code 
                            << " \"" << MadLions::keycodeName(code) << "\""
                            << " (val " << val << ")" << std::dec << std::endl;
            }

            // 1. Determine which mapped keys are above the minimum threshold
            std::unordered_set<uint16_t> currentMappedKeys;
            for (const auto& [code, val] : keys) {
                if (keyToNote.count(code) && val >= MIN_THRESHOLD) {
                    currentMappedKeys.insert(code);
                }
            }

            // 2. Note Off for released keys
            for (uint16_t code : activeNotes) {
                if (currentMappedKeys.find(code) == currentMappedKeys.end()) {
                    std::array<uint8_t, 3> msg = {0x80, keyToNote[code], 0};
                    midiOut.sendMessage(msg.data(), msg.size());
                }
            }

            // 3. Note On / Poly aftertouch for active keys
            for (uint16_t code : currentMappedKeys) {
                float val = keys.at(code);
                uint8_t velocity = analogToVelocity(val);

                if (activeNotes.find(code) == activeNotes.end()) {
                    // First press → Note On
                    std::array<uint8_t, 3> msg = {0x90, keyToNote[code], velocity};
                    midiOut.sendMessage(msg.data(), msg.size());
                } else {
                    // Held → Polyphonic aftertouch (same scaled value)
                    std::array<uint8_t, 3> polyAT = {static_cast<uint8_t>(0xA0), keyToNote[code], velocity};
                    midiOut.sendMessage(polyAT.data(), polyAT.size());
                }
            }

            activeNotes = currentMappedKeys;
        });

        std::cout << "MadLions MIDI bridge running. Press Ctrl+C to exit.\n";
        while (true) {
            if (!keyboard.poll(100)) {
                break;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}