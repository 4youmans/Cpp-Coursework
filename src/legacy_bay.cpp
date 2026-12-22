#include "course/input.hpp"
#include "course/loading_bay.hpp"

#include <algorithm>

namespace course {
namespace {
struct BayState {
    std::size_t limit;
    std::deque<int> ids;
};

void append(BayState& state, int id, std::ostream& out) {
    if (std::find(state.ids.begin(), state.ids.end(), id) != state.ids.end())
        out << "DUPLICATE\n";
    else if (state.ids.size() == state.limit) out << "FULL\n";
    else { state.ids.push_back(id); out << "OK\n"; }
}
}

void run_legacy_bay(std::istream& in, std::ostream& out) {
    BayState state{static_cast<std::size_t>(integer(in, 1, 100)), {}};
    const auto n = count(in);
    for (std::size_t i = 0; i < n; ++i) {
        const auto command = token(in);
        if (command == "add") {
            append(state, static_cast<int>(integer(in, 1, 1'000'000)), out);
        } else if (command == "peek" || command == "take") {
            if (state.ids.empty()) out << "EMPTY\n";
            else {
                out << state.ids.front() << '\n';
                if (command == "take") state.ids.pop_front();
            }
        } else if (command == "list") {
            if (state.ids.empty()) out << "EMPTY\n";
            else write_values(out, state.ids);
        } else out << "INVALID\n";
    }
}
}
