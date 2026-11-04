#include "connection.hpp"
#include "config.hpp"
#include <WiFi.h>

void WiFiConnection::init() {
    WiFi.mode(WIFI_STA);          // set wifi mode
    WiFi.persistent(false);       // store WiFi config in SDK flash area
    WiFi.setAutoReconnect(false); // disable automatic reconnection
}

void WiFiConnection::connect() {
    if (state == NOT_CONNECTED) {
        WiFi.begin(config::WIFI_SSID, config::WIFI_PASSWORD);
        start = millis();
        state = CONNECTING;
    }
}

void WiFiConnection::disconnect() {
    if (state == CONNECTING || state == CONNECTED) {
        WiFi.disconnect();
        state = NOT_CONNECTED;
        stream.println("[WIFI] Disconnected");
    }
}

void WiFiConnection::timeout() {
    WiFi.disconnect();
    state = NOT_CONNECTED;
    stream.println("[WIFI] Connection attempt timed out");
}

WiFiConnection::State WiFiConnection::getState() const {
    return state;
}

void WiFiConnection::update() {
    if (state == CONNECTING) {
        // case: connection successful
        if (WiFi.status() == WL_CONNECTED) {
            stream.println("[WIFI] Connected");
            state = CONNECTED;
            return;
        }

        // case: timeout
        unsigned long now = millis();
        if (now - start >= config::WIFI_TIMEOUT_MS) {
            timeout();
        }
    }

    else if (state == CONNECTED) {
        // monitor for broken connection
        if (WiFi.status() != WL_CONNECTED) {
            stream.println("[WIFI] Connection lost");
            state = NOT_CONNECTED;
        }
    }

    // NOT CONNECTED: idle
}

const char* WiFiConnection::getUsage() const {
    return "wifi [state|connect|disconnect|ip|rssi]";
}

void WiFiConnection::handle(size_t argc, const char* const* argv) {
    if (argc == 1) {
        stream.printf("usage: %s\n", getUsage());
    } else {
        std::string_view flag = argv[1];

        // state
        if (flag == "state") {
            stream.printf("[WIFI] State: %s\n", toString(state).data());
        }

        // connect
        else if (flag == "connect") {
            connect();
        }

        // disconnect
        else if (flag == "disconnect") {
            disconnect();
        }

        // ip
        else if (flag == "ip") {
            if (state == CONNECTED) {
                stream.print("IP: ");
                stream.println(WiFi.localIP());
            } else {
                stream.println("[WIFI] No connection");
            }
        }

        // rssi
        else if (flag == "rssi") {
            if (state == CONNECTED) {
                stream.print("RSSI: ");
                stream.println(WiFi.RSSI());
            } else {
                stream.println("[WIFI] No connection");
            }
        }

        // default
        else {
            stream.printf("[WIFI] Unknown flag \"%s\"\n", flag.data());
        }
    }
}
