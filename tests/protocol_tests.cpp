#include "Protocol.h"
#include <cstdlib>
#include <iostream>
#include <string>
namespace {
void expect(bool condition, const std::string& message) {
    if (!condition) { std::cerr << "FAILED: " << message << '\n'; std::exit(EXIT_FAILURE); }
}
}
int main() {
    DeviceRegistry registry;
    expect(!registry.process_request(nlohmann::json::array()).value("ok", true), "reject non-object");
    expect(!registry.process_request(nlohmann::json::object()).value("ok", true), "reject missing action");
    const auto created = registry.process_request({{"action","create_device"},{"device_name","sensor-01"}});
    expect(created.value("ok", false), "create valid device");
    expect(registry.size() == 1U, "registry size");
    expect(!registry.process_request({{"action","create_device"},{"device_name","sensor-01"}}).value("ok", true),
           "reject duplicate device");
    const auto status = registry.process_request({{"action","get_device_status"},{"device_name","sensor-01"}});
    expect(status.value("ok", false), "return known device status");
    expect(status.value("status", std::string{}) == "operational", "status value");
    expect(!registry.process_request({{"action","get_device_status"},{"device_name","missing"}}).value("ok", true),
           "reject unknown device");
    expect(!registry.process_request({{"action","shutdown"}}).value("ok", true), "reject unknown action");
    std::cout << "All protocol tests passed.\n";
    return EXIT_SUCCESS;
}
