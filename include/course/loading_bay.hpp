#pragma once

#include <cstddef>
#include <deque>
#include <istream>
#include <optional>
#include <ostream>
#include <set>

namespace course {

enum class AddResult { added, full, duplicate };

class LoadingBay {
public:
    explicit LoadingBay(std::size_t capacity) : capacity_(capacity) {}
    AddResult add(int id);
    std::optional<int> peek() const;
    std::optional<int> take();
    const std::deque<int>& waiting() const noexcept { return queue_; }
private:
    std::size_t capacity_;
    std::deque<int> queue_;
    std::set<int> present_;
};

void run_bay(std::istream& in, std::ostream& out);
void run_legacy_bay(std::istream& in, std::ostream& out);
}
