#include "sw.h"

#include <memory>
#include <optional>
#include <print>
#include <cstdio>
#include <windows.h>



namespace sw {

class terminal_setter::impl {
    HANDLE hconsole_ {};
    std::optional<DWORD> init_mode_ {};

public:
    impl() {
        hconsole_ = GetStdHandle(STD_OUTPUT_HANDLE);
        if (!hconsole_) {
            return;
        }

        DWORD init_mode{};
        bool get_result = GetConsoleMode(hconsole_, &init_mode);
        if (!get_result) {
            return;
        }
        init_mode_ = init_mode;

        init_mode |= ENABLE_PROCESSED_INPUT;
        init_mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING; // ANSI sequences work

        [[maybe_unused]] bool set_result = SetConsoleMode(hconsole_, init_mode);
        std::print("\x1b[?25l"); // Hide the cursor
        std::fflush(stdout);     // TODO:  Needed?
    }

    ~impl() {
        if (!hconsole_ || !init_mode_) {
            return;
        }

        std::println("\x1b[?25h");
        std::fflush(stdout); // TODO:  Needed?

        SetConsoleMode(hconsole_, *init_mode_);
    }
};

terminal_setter::terminal_setter() {
    p_ = std::make_unique<impl>();
}

terminal_setter::~terminal_setter() {
    //...
}


} // namespace sw

