#include "MadLionsHE.hpp"
#include "HidApiMadLionsBackend.hpp"

int main() {
    // Enumerate and open the first MadLions device
    hid_device* raw = hid_open(0x373b, 0x1054, nullptr);  // accept any product ID
    if (!raw) {
        printf("No MadLions keyboard found.\n");
        return 1;
    }

    auto backend = std::make_unique<MadLions::HidApiDevice>();
    MadLions::MadLionsHE keyboard(std::move(backend));

    keyboard.start([](const auto& activeKeys) {
        // activeKeys is a map of keycode -> 0.0..1.0
        for (auto& [code, val] : activeKeys) {
            if (val > 0.2)
            printf("Key 0x%04X = %.3f\n", code, val);
        }
    });

    // Polling loop (run in a thread or your own event loop)
    while (true) {
        if (!keyboard.poll(100)) {
            // Handle disconnect or error
            break;
        }
    }

    keyboard.stop();
    return 0;
}