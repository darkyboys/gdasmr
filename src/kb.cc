#include <X11/Xlib.h>
#include <X11/extensions/XInput2.h>
#include <cstdlib>
#include <cstdio>
#include <thread>
#include <random>
#include <sstream>

void play_thock() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<> pitch_shift(-80.0, 80.0); // semitones × 100

    double shift = pitch_shift(gen);

    std::ostringstream cmd;
    cmd << "sox thock.wav -d pitch " << shift << " > /dev/null 2>&1";

    system(cmd.str().c_str());
}

int main() {
    Display* dpy = XOpenDisplay(NULL);
    if (!dpy) return 1;

    int xi_opcode, event, error;
    if (!XQueryExtension(dpy, "XInputExtension", &xi_opcode, &event, &error)) return 1;

    Window root = DefaultRootWindow(dpy);
    XIEventMask evmask;
    unsigned char mask[(XI_LASTEVENT + 7)/8] = {0};
    evmask.deviceid = XIAllDevices;
    evmask.mask_len = sizeof(mask);
    evmask.mask = mask;
    XISetMask(mask, XI_KeyPress);

    XISelectEvents(dpy, root, &evmask, 1);
    XFlush(dpy);

    printf("🧈 Creamy thocker (with pitch spice) ready!\n");

    while (true) {
        XEvent ev;
        XNextEvent(dpy, &ev);
        if (ev.xcookie.type == GenericEvent &&
            ev.xcookie.extension == xi_opcode &&
            XGetEventData(dpy, &ev.xcookie)) {

            if (ev.xcookie.evtype == XI_KeyPress) {
                std::thread(play_thock).detach();
            }

            XFreeEventData(dpy, &ev.xcookie);
            }
    }

    return 0;
}
