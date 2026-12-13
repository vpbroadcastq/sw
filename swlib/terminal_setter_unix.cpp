#include "sw.h"

#include <memory>
#include <optional>
#include <termios.h>
#include <print>
#include <cstdio>
#include <unistd.h>


namespace sw {

class terminal_setter::impl {
    std::optional<termios> termset_ {}; // "terminal settings"

public:
    impl() {
        std::print("\x1b[?25l"); // Hide the cursor
        std::fflush(stdout);     // TODO:  Needed?

        termios initial {};
        int get_result = tcgetattr(STDOUT_FILENO, &initial);
        if (get_result != 0) {
            return;
        }
        termset_ = initial;

        // Prevent ^C from appearing when the user kills the process via ctrl+c
        initial.c_lflag &= ~ECHOCTL;
        [[maybe_unused]] int set_result = tcsetattr(STDOUT_FILENO, TCSANOW, &initial);
    }

    ~impl() {
        std::println("\x1b[?25h");

        if (termset_) {
            [[maybe_unused]] int r = tcsetattr(STDOUT_FILENO, TCSANOW, &(*termset_));
        }
        std::fflush(stdout); // TODO:  Needed?
    }
};

terminal_setter::terminal_setter() {
    p_ = std::make_unique<impl>();
}

terminal_setter::~terminal_setter() {
    //...
}


} // namespace sw

