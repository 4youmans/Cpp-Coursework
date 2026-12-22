#pragma once

#include <charconv>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

namespace course {

class InputError final : public std::runtime_error {
public:
    InputError() : std::runtime_error("invalid input") {}
};

inline std::string token(std::istream& in) {
    std::string result;
    if (!(in >> result)) throw InputError{};
    return result;
}

inline std::int64_t integer(std::istream& in, std::int64_t low = -1'000'000,
                            std::int64_t high = 1'000'000) {
    const auto text = token(in);
    std::int64_t value{};
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || end != text.data() + text.size() ||
        value < low || value > high) throw InputError{};
    return value;
}

inline double real(std::istream& in, double low = -1'000'000, double high = 1'000'000) {
    const auto text = token(in);
    try {
        std::size_t end{};
        const double value = std::stod(text, &end);
        if (end != text.size() || !std::isfinite(value) || value < low || value > high)
            throw InputError{};
        return value;
    } catch (const std::invalid_argument&) {
        throw InputError{};
    } catch (const std::out_of_range&) {
        throw InputError{};
    }
}

inline std::size_t count(std::istream& in) {
    return static_cast<std::size_t>(integer(in, 0, 10'000));
}

inline std::vector<std::int64_t> values(std::istream& in) {
    const auto n = count(in);
    std::vector<std::int64_t> result;
    result.reserve(n);
    for (std::size_t i = 0; i < n; ++i) result.push_back(integer(in));
    return result;
}

template<class Range>
void write_values(std::ostream& out, const Range& range) {
    bool first = true;
    for (const auto& value : range) {
        if (!first) out << ' ';
        out << value;
        first = false;
    }
    out << '\n';
}
}
