#include "MadLionsHE.hpp"
#include "HidApiMadLionsBackend.hpp"
#include <RtMidi.h>
#include <iostream>
#include <unordered_set>
#include <map>
#include <array>
#include <string>
#include <algorithm>
#include <thread>
#include <chrono>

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
};

int main() {
    try {
        auto backend = std::make_unique<MadLions::HidApiDevice>();
        MadLions::MadLionsHE keyboard(std::move(backend));

        RtMidiOut midiOut;

        unsigned int nPorts = midiOut.getPortCount();
        if (nPorts == 0) {
            std::cerr << "No MIDI output ports found. Is loopMIDI running?\n";
            return 1;
        }

        std::cout << "Available MIDI output ports:\n";
        for (unsigned int i = 0; i < nPorts; ++i) {
            std::cout << i << ": " << midiOut.getPortName(i) << '\n';
        }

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

        // ignore anything lighter 0.1f, this is because HAL effect keyboards may sometimes trigger with really low values even if the user is not pressing the key
        const float MIN_THRESHOLD = 0.1f;   
        const int   VELOCITY_MIN  = 10;
        const int   VELOCITY_MAX  = 100;

        auto analogToVelocity = [&](float val) -> uint8_t {
            if (val < MIN_THRESHOLD) return 0;
            if (val > 1.0f) val = 1.0f;
            float curved = std::pow(val, 0.5f);  // square-root curve for better low-end response
            int v = static_cast<int>(curved * static_cast<float>(VELOCITY_MAX));
            return static_cast<uint8_t>(std::min(127, std::max(VELOCITY_MIN, v)));
        };

        std::unordered_set<uint16_t> activeNotes;

        keyboard.start([&](const std::unordered_map<uint16_t, float>& keys) {
            for (auto& [code, val] : keys) {
                if (val > 0.0f) {
                    std::cout << "Keycode: 0x" << std::hex << code 
                            << " \"" << MadLions::keycodeName(code) << "\""
                            << " (val " << val << ")"
                            << " [vel=" << static_cast<int>(analogToVelocity(val)) << "]"
                            << std::dec << std::endl;
                }
            }

            std::unordered_set<uint16_t> currentMappedKeys;
            for (const auto& [code, val] : keys) {
                if (keyToNote.count(code) && val >= MIN_THRESHOLD) {
                    currentMappedKeys.insert(code);
                }
            }

            for (uint16_t code : activeNotes) {
                if (currentMappedKeys.find(code) == currentMappedKeys.end()) {
                    std::array<uint8_t, 3> msg = {0x80, keyToNote[code], 0};
                    midiOut.sendMessage(msg.data(), msg.size());
                }
            }

            for (uint16_t code : currentMappedKeys) {
                float val = keys.at(code);

                if (activeNotes.find(code) == activeNotes.end()) {
                    uint8_t velocity = analogToVelocity(val);
                    std::array<uint8_t, 3> msg = {0x90, keyToNote[code], velocity};
                    midiOut.sendMessage(msg.data(), msg.size());
                } else {
                    uint8_t pressure = static_cast<uint8_t>(std::min(127.0f, val * 127.0f));
                    std::array<uint8_t, 3> polyAT = {static_cast<uint8_t>(0xA0), keyToNote[code], pressure};
                    midiOut.sendMessage(polyAT.data(), polyAT.size());
                }
            }

            activeNotes = currentMappedKeys;
        });

        std::cout << "MadLions MIDI bridge running. Press Ctrl+C to exit.\n";
        while (true) {
            if (!keyboard.poll(0)) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}