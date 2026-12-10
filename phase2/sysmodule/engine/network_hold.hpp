#pragma once
// Keeps the console's Wi-Fi up while music streams. A background service is no
// one to nifm: during a game that does not use the network nothing asks for the
// connection, and the console drops it about a minute in ("Network interface is
// not configured"). A submitted request is that ask. (The same file is in SwitchU.)
#include <switch.h>

class NetworkHold {
public:
    // Called every loop: true while playing, false when paused or stopped.
    void want(bool on) {
        if (on == held_) return;
        if (on) {
            if (!ready_) {
                if (R_FAILED(nifmInitialize(NifmServiceType_User))) return;
                ready_ = true;
            }
            if (R_FAILED(nifmCreateRequest(&request_, true))) return;
            if (R_FAILED(nifmRequestSubmit(&request_))) {
                nifmRequestClose(&request_);
                return;
            }
        } else {
            nifmRequestCancel(&request_);
            nifmRequestClose(&request_);
        }
        held_ = on;
    }
    bool held() const { return held_; }
    // For the log: 3 is Available (the console keeps the connection for it).
    int state() {
        NifmRequestState s = NifmRequestState_Invalid;
        if (held_) nifmGetRequestState(&request_, &s);
        return static_cast<int>(s);
    }
    ~NetworkHold() {
        want(false);
        if (ready_) nifmExit();
    }

private:
    NifmRequest request_{};
    bool held_ = false;
    bool ready_ = false;
};
