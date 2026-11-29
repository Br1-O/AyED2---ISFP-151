#include "domain/valueObjects/IdGenerator.hpp"

#include <iomanip>
#include <map>
#include <mutex>
#include <sstream>

std::string nextId(const std::string& prefix) {
    static std::mutex mutex;
    static std::map<std::string, unsigned long long> counters;

    std::lock_guard<std::mutex> lock(mutex);
    unsigned long long& value = counters[prefix];
    ++value;

    std::ostringstream output;
    output << prefix << '-' << std::setw(4) << std::setfill('0') << value;
    return output.str();
}
