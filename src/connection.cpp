#include "connection.hpp"
#include "config.hpp"
#include <WiFi.h>

void WiFiConnection::retry() {
    stream.println("[WIFI] Retrying connection...");
    WiFi.disconnect(true);
    WiFi.begin(config::WIFI_SSID, config::WIFI_PASSWORD);
    last = millis();
    state = CONNECTING;
}

void WiFiConnection::timeout() {
    stream.printf("[WIFI] Connection timed out, retrying in %lu seconds...\n", config::WIFI_RETRY_MS / 1000);
    WiFi.disconnectAsync();
    last = millis();
    state = NOT_CONNECTED;
}

WiFiConnection::State WiFiConnection::getState() const {
    return state;
}

void WiFiConnection::update() {
    if (state == INIT) {
        WiFi.mode(WIFI_STA);                                  // set wifi mode
        WiFi.persistent(false);                               // store WiFi config in SDK flash area
        WiFi.setAutoReconnect(false);                         // disable automatic reconnection
        WiFi.begin(config::WIFI_SSID, config::WIFI_PASSWORD); // begin
        last = millis();
        state = CONNECTING;
    }

    else if (state == NOT_CONNECTED) {
        // auto retry
        unsigned long now = millis();
        if (now - last >= config::WIFI_RETRY_MS) {
            retry();
        }
    }

    else if (state == CONNECTING) {
        auto status = WiFi.status();

        // case 1: connection successful
        if (status == WL_CONNECTED) {
            stream.println("[WIFI] Connected");
            state = CONNECTED;
            return;
        }

        // case 2: timeout
        unsigned long now = millis();
        if (now - last >= config::WIFI_TIMEOUT_MS) {
            timeout();
        }
    }

    else if (state == CONNECTED) {
        // check for broken connection
        if (WiFi.status() != WL_CONNECTED) {
            stream.println("[WIFI] Connection lost");
            last = millis();
            state = NOT_CONNECTED;
        }
    }
    // else FAILED, wait for manual retry
}

const char* WiFiConnection::getUsage() const {
    return "wifi [state|ip|rssi|retry]";
}

void WiFiConnection::handle(size_t argc, const char* const* argv) {
    if (argc == 1) {
        stream.printf("usage: %s\n", getUsage());
    } else {
        std::string_view flag = argv[1];
        if (flag == "state") {
            stream.printf("%s\n", toString(state).data());
        }

        else if (flag == "ip") {
            if (state == CONNECTED) {
                stream.print("IP: ");
                stream.println(WiFi.localIP());
            } else {
                stream.println("[WIFI] No connection");
            }
        }

        else if (flag == "rssi") {
            if (state == CONNECTED) {
                stream.print("RSSI: ");
                stream.println(WiFi.RSSI());
            } else {
                stream.print("[WIFI] No connection");
            }
        }

        else if (flag == "retry") {
            retry();
        }

        else {
            stream.printf("[WIFI] Unknown flag \"%s\"\n", flag.data());
        }
    }
}
