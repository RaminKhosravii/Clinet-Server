#include "Protocol.h"
#include <algorithm>

nlohmann::json DeviceRegistry::process_request(const nlohmann::json& request) {
    if (!request.is_object()) return {{"ok", false}, {"error", "Request must be a JSON object."}};
    const auto action_it = request.find("action");
    if (action_it == request.end() || !action_it->is_string())
        return {{"ok", false}, {"error", "The action field is required and must be a string."}};

    const std::string action = action_it->get<std::string>();
    if (action == "create_device") {
        const auto name_it = request.find("device_name");
        if (name_it == request.end() || !name_it->is_string())
            return {{"ok", false}, {"error", "The device_name field is required."}};
        const std::string name = name_it->get<std::string>();
        if (name.empty() || name.size() > 64 ||
            std::any_of(name.begin(), name.end(), [](unsigned char c) { return c < 0x20 || c == 0x7f; }))
            return {{"ok", false}, {"error", "Device names must contain 1-64 printable bytes."}};
        if (!devices_.insert(name).second)
            return {{"ok", false}, {"error", "A device with that name already exists."}};
        return {{"ok", true}, {"message", "Device created successfully."}, {"device_name", name}};
    }

    if (action == "get_device_status") {
        const auto name_it = request.find("device_name");
        if (name_it == request.end() || !name_it->is_string())
            return {{"ok", false}, {"error", "The device_name field is required."}};
        const std::string name = name_it->get<std::string>();
        if (devices_.find(name) == devices_.end())
            return {{"ok", false}, {"error", "Device not found."}, {"device_name", name}};
        return {{"ok", true}, {"device_name", name}, {"status", "operational"}};
    }
    return {{"ok", false}, {"error", "Unknown action."}};
}
std::size_t DeviceRegistry::size() const noexcept { return devices_.size(); }
