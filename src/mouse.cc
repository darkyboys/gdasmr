#include <iostream>
#include <fstream>
#include <string>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>
#include <linux/uinput.h>
#include <cstring>    // for memset
#include <cstdint>    // for uint16_t, int32_t
#include <cstdlib>    // for system
#include <ctime>

std::ofstream logFile("input_log.txt", std::ios::app);

void logEvent(const std::string &eventDesc) {
    std::cout << eventDesc << std::endl;
    if (logFile.is_open()) {
        logFile << eventDesc << std::endl;
    }
}

int setupUInput() {
    int uinp_fd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    if (uinp_fd < 0) {
        std::cerr << "Failed to open /dev/uinput. Are you root?" << std::endl;
        exit(1);
    }

    struct uinput_user_dev uinp;
    memset(&uinp, 0, sizeof(uinp));
    snprintf(uinp.name, UINPUT_MAX_NAME_SIZE, "global_input_uinput");
    uinp.id.bustype = BUS_USB;
    uinp.id.vendor  = 0x1234;
    uinp.id.product = 0x5678;
    uinp.id.version = 1;

    ioctl(uinp_fd, UI_SET_EVBIT, EV_KEY);
    ioctl(uinp_fd, UI_SET_EVBIT, EV_SYN);

    // Enable keyboard keys
    for (int i = 0; i < 256; i++) {
        ioctl(uinp_fd, UI_SET_KEYBIT, i);
    }

    // Enable mouse buttons
    ioctl(uinp_fd, UI_SET_KEYBIT, BTN_LEFT);
    ioctl(uinp_fd, UI_SET_KEYBIT, BTN_RIGHT);
    ioctl(uinp_fd, UI_SET_KEYBIT, BTN_MIDDLE);

    if (write(uinp_fd, &uinp, sizeof(uinp)) < 0) {
        std::cerr << "Failed to write uinput device" << std::endl;
        exit(1);
    }

    if (ioctl(uinp_fd, UI_DEV_CREATE) < 0) {
        std::cerr << "Failed to create uinput device" << std::endl;
        exit(1);
    }

    return uinp_fd;
}

void emitEvent(int uinp_fd, uint16_t type, uint16_t code, int32_t value) {
    struct input_event ev;
    memset(&ev, 0, sizeof(ev));
    gettimeofday(&ev.time, nullptr);
    ev.type = type;
    ev.code = code;
    ev.value = value;
    write(uinp_fd, &ev, sizeof(ev));

    // sync
    memset(&ev, 0, sizeof(ev));
    gettimeofday(&ev.time, nullptr);
    ev.type = EV_SYN;
    ev.code = SYN_REPORT;
    ev.value = 0;
    write(uinp_fd, &ev, sizeof(ev));
}

int main() {
    srand(time(nullptr));

    std::string devicePath;
    std::cout << "Enter the raw input device path (e.g., /dev/input/event3): ";
    std::cin >> devicePath;

    int fd = open(devicePath.c_str(), O_RDONLY);
    if (fd < 0) {
        std::cerr << "Failed to open device: " << devicePath << std::endl;
        return 1;
    }

    int uinp_fd = setupUInput();

    logEvent("Listening to device: " + devicePath);

    struct input_event ev;
    while (true) {
        ssize_t n = read(fd, &ev, sizeof(ev));
        if (n != sizeof(ev)) continue;

        // Only handle key presses and mouse buttons
        if (ev.type == EV_KEY) {
            if (ev.code < 256 || ev.code == BTN_LEFT || ev.code == BTN_RIGHT || ev.code == BTN_MIDDLE) {
                std::string desc = "Key/Button " + std::to_string(ev.code) + (ev.value ? " pressed" : " released");
                logEvent(desc);

                emitEvent(uinp_fd, EV_KEY, ev.code, ev.value);

                if (ev.value) { // play sound only on press
                    std::string soundFile = "click.mp3";
                    double pitch = 0.8 + ((rand() % 41) / 100.0); // 0.8 - 1.2
                    std::string cmd = "ffplay -nodisp -autoexit -af \"asetrate=44100*" + std::to_string(pitch) + "\" " + soundFile + " &";
                    system(cmd.c_str());
                }
            }
        }
    }

    close(fd);
    ioctl(uinp_fd, UI_DEV_DESTROY);
    close(uinp_fd);
    if (logFile.is_open()) logFile.close();

    return 0;
}
