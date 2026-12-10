#ifndef PROTOCOL_H
#define PROTOCOL_H
#include "json.hpp"
#include <cstddef>
#include <string>
#include <unordered_set>

class DeviceRegistry {
public:
    nlohmann::json process_request(const nlohmann::json& request);
    std::size_t size() const noexcept;
private:
    std::unordered_set<std::string> devices_;
};
#endif
