#include "connection.hpp"
#include "config.hpp"
#include <WiFi.h>

void WiFiConnection::retry() {
    WiFi.mode(WIFI_STA); // set wifi mode
    WiFi.begin(config::WIFI_SSID, config::WIFI_PASSWORD);
    start = millis();
    state = State::CONNECTING;
}

void WiFiConnection::timeout() {
    WiFi.disconnect(true);
    last = millis();
    state = State::NOT_CONNECTED;
}

void WiFiConnection::disconnect() {
    WiFi.disconnect(true);
    state = State::NOT_CONNECTED;
}

void WiFiConnection::init() {
    WiFi.persistent(false);                  // store WiFi config in RAM
    WiFi.setAutoReconnect(false);            // disable automatic reconnection
    last = millis() - config::WIFI_RETRY_MS; // allows first attempt immediately
}

bool WiFiConnection::request(Program* program) {
    for (size_t i = 0; i < clientCount; ++i) {
        if (clients[i] == program) {
            return true;
        }
    }

    if (clientCount == config::WIFI_MAX_CLIENTS) {
        return false;
    }

    clients[clientCount++] = program;
    return true;
}

void WiFiConnection::finish(Program* program) {
    // remove client for list if in list
    size_t i = 0;
    for (size_t i = 0; i < clientCount; ++i) {
        if (clients[i] == program) {
            // remove at index
            for (size_t j = i + 1; j < clientCount; ++j) {
                clients[j - 1] = clients[j];
            }
            --clientCount;
            return;
        }
    }
}

WiFiConnection::State WiFiConnection::getState() const {
    return state;
}

void WiFiConnection::update() {
    unsigned long now = millis();
    if (state == State::NOT_CONNECTED) {
        // retry if there are clients
        if (clientCount > 0) {
            if (now - last >= config::WIFI_RETRY_MS) {
                retry();
                stream.println("[WIFI] Connecting...");
            }
        }
    }

    else if (state == State::CONNECTING) {
        // case: connection successful
        if (WiFi.status() == WL_CONNECTED) {
            stream.println("[WIFI] Connected");
            state = State::CONNECTED;
        }

        // case: no more interest
        else if (clientCount == 0) {
            disconnect(); // silent
        }

        // case: timeout
        else {
            if (now - start >= config::WIFI_TIMEOUT_MS) {
                timeout();
                stream.println("[WIFI] Connection attempt timed out");
            }
        }
    }

    else if (state == State::CONNECTED) {
        // case: connection broken
        if (WiFi.status() != WL_CONNECTED) {
            stream.println("[WIFI] Connection lost");
            state = State::NOT_CONNECTED;
        }

        // case: no more interest
        else if (clientCount == 0) {
            disconnect(); // silent
            stream.println("[WIFI] Disconnected");
        }
    }
}

const char* WiFiConnection::getUsage() const {
    return "wifi [state|ip|rssi|debug connect|debug disconnect]";
}

void WiFiConnection::handle(size_t argc, const char* const* argv) {
    if (argc < 2) {
        stream.printf("usage: %s\n", getUsage());
    } else {
        std::string_view flag = argv[1];

        // state
        if (flag == "state") {
            stream.printf("[WIFI] State: %s\n", toString(state).data());
        }

        // debug connect / disconnect: WiFiConnection acts as its own client
        else if (flag == "debug") {
            if (argc < 3) {
                stream.printf("usage: %s\n", getUsage());
            } else {
                std::string_view mode = argv[2];
                if (mode == "connect") {
                    if (!request(this)) {
                        stream.println("[WIFI] client list full");
                    }
                } else if (mode == "disconnect") {
                    finish(this);
                } else {
                    stream.printf("[WIFI] Unknown mode \"%s\"\n", mode.data());
                }
            }
        }

        // ip
        else if (flag == "ip") {
            if (state == State::CONNECTED) {
                stream.print("IP: ");
                stream.println(WiFi.localIP());
            } else {
                stream.println("[WIFI] No connection");
            }
        }

        // rssi
        else if (flag == "rssi") {
            if (state == State::CONNECTED) {
                stream.print("RSSI: ");
                stream.println(WiFi.RSSI());
            } else {
                stream.println("[WIFI] No connection");
            }
        }

        // default: unknown flag
        else {
            stream.printf("[WIFI] Unknown flag \"%s\"\n", flag.data());
        }
    }
}
