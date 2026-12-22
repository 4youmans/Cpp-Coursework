#include "course/course.hpp"
#include "course/input.hpp"
#include "course/loading_bay.hpp"

namespace course {
AddResult LoadingBay::add(int id) {
    if (present_.find(id) != present_.end()) return AddResult::duplicate;
    if (queue_.size() >= capacity_) return AddResult::full;
    queue_.push_back(id);
    present_.insert(id);
    return AddResult::added;
}

std::optional<int> LoadingBay::peek() const {
    if (queue_.empty()) return std::nullopt;
    return queue_.front();
}

std::optional<int> LoadingBay::take() {
    const auto next = peek();
    if (next) {
        queue_.pop_front();
        present_.erase(*next);
    }
    return next;
}

void run_bay(std::istream& in, std::ostream& out) {
    LoadingBay bay(static_cast<std::size_t>(integer(in, 1, 100)));
    const auto commands = count(in);
    for (std::size_t i = 0; i < commands; ++i) {
        const auto command = token(in);
        if (command == "add") {
            const auto id = static_cast<int>(integer(in, 1, 1'000'000));
            const auto result = bay.add(id);
            if (result == AddResult::added) out << "OK\n";
            else if (result == AddResult::full) out << "FULL\n";
            else out << "DUPLICATE\n";
        } else if (command == "peek" || command == "take") {
            const auto id = command == "peek" ? bay.peek() : bay.take();
            if (id) out << *id << '\n';
            else out << "EMPTY\n";
        } else if (command == "list") {
            if (bay.waiting().empty()) out << "EMPTY\n";
            else write_values(out, bay.waiting());
        } else {
            out << "INVALID\n";
        }
    }
}

namespace lessons {
const std::vector<Exercise>& refactoring() {
    static const std::vector<Exercise> tasks = {
        {"Очередь погрузки после рефакторинга", run_bay},
    };
    return tasks;
}
}
}
