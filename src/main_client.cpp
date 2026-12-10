#include "Client.h"
#include <exception>
#include <iostream>
int main() {
    try { Client client; client.show_Menu(); }
    catch (const std::exception& error) {
        std::cerr << "Fatal client error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
