#include "course/course.hpp"
#include "course/input.hpp"

#include <algorithm>
#include <iterator>
#include <list>
#include <map>
#include <string>
#include <utility>

namespace course::lessons {
namespace {

void rises(std::istream& in, std::ostream& out) {
    const auto samples = values(in);
    std::size_t result = 0;
    for (std::size_t i = 1; i < samples.size(); ++i)
        if (samples[i] > samples[i - 1]) ++result;
    out << "rises=" << result << "\ndifferences=";
    if (samples.size() < 2) { out << "EMPTY\n"; return; }
    for (std::size_t i = 1; i < samples.size(); ++i) {
        if (i > 1) out << ' ';
        out << samples[i] - samples[i - 1];
    }
    out << '\n';
}

void erase_negative(std::istream& in, std::ostream& out) {
    auto samples = values(in);
    std::size_t removed = 0;
    for (auto it = samples.begin(); it != samples.end();) {
        if (*it < 0) { it = samples.erase(it); ++removed; }
        else ++it;
    }
    out << "removed=" << removed << "\nvalues=";
    if (samples.empty()) out << "EMPTY\n";
    else write_values(out, samples);
}

void update_queue(std::istream& in, std::ostream& out) {
    const auto n = count(in);
    std::list<std::string> jobs;
    for (std::size_t i = 0; i < n; ++i) jobs.push_back(token(in));
    const auto urgent = token(in);
    const auto cancelled = token(in);
    auto place = jobs.begin();
    if (place != jobs.end()) ++place;
    jobs.insert(place, urgent);
    const auto show = [&] {
        if (jobs.empty()) out << "EMPTY\n";
        else write_values(out, jobs);
    };
    show();
    jobs.remove(cancelled);
    show();
    if (!jobs.empty()) jobs.splice(jobs.begin(), jobs, std::prev(jobs.end()));
    show();
}

void stock_totals(std::istream& in, std::ostream& out) {
    const auto n = count(in);
    std::map<std::string, std::int64_t> stock;
    for (std::size_t i = 0; i < n; ++i) {
        const auto label = token(in);
        const auto quantity = integer(in, 0, 1'000'000);
        stock[label] += quantity;
    }
    const auto query = token(in);
    const auto found = stock.find(query);
    if (found == stock.end()) out << "NOT_FOUND\n";
    else out << "quantity=" << found->second << '\n';
    for (const auto& [label, quantity] : stock) out << label << '=' << quantity << '\n';
}

void grouped_schedule(std::istream& in, std::ostream& out) {
    const auto n = count(in);
    std::multimap<std::int64_t, std::string> schedule;
    for (std::size_t i = 0; i < n; ++i) {
        const auto priority = integer(in, 1, 100);
        auto job = token(in);
        schedule.emplace(priority, std::move(job));
    }
    const auto requested = integer(in, 1, 100);
    const auto [first, last] = schedule.equal_range(requested);
    out << "count=" << schedule.count(requested) << '\n';
    if (first == last) { out << "EMPTY\n"; return; }
    for (auto it = first; it != last; ++it) out << it->second << '\n';
}
}

const std::vector<Exercise>& containers() {
    static const std::vector<Exercise> tasks = {
        {"Подсчёт соседних возрастаний", rises},
        {"Удаление отрицательных элементов итератором", erase_negative},
        {"Вставка, отмена и перенос в list", update_queue},
        {"Сводка остатков с map", stock_totals},
        {"Выбор записей из multimap", grouped_schedule},
    };
    return tasks;
}
}
