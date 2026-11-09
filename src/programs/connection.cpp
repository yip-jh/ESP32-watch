#include "programs/connection.hpp"
#include "config.hpp"

#include <WiFi.h>

// ======== HELPERS ========

static constexpr std::string_view toString(WiFiConnection::State state) {
    switch (state) {
        case WiFiConnection::State::NOT_CONNECTED: return "Not connected";
        case WiFiConnection::State::CONNECTING:    return "Connecting";
        case WiFiConnection::State::CONNECTED:     return "Connected";
    }
    return "Unknown";
}

// ======== PRIVATE METHODS ========

void WiFiConnection::retry() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(config::WIFI_SSID, config::WIFI_PASSWORD);
    connectionStartTime = millis();
    state               = State::CONNECTING;
}

void WiFiConnection::timeout() {
    WiFi.disconnect(true);
    lastConnectionTime = millis();
    state              = State::NOT_CONNECTED;
}

void WiFiConnection::disconnect() {
    WiFi.disconnect(true);
    state = State::NOT_CONNECTED;
}

// ======== PUBLIC METHODS ========

void WiFiConnection::handle(size_t argc, const ArgArray& argv) {
    if (argc < 2) {
        stream.println(getFullUsage());
        return;
    }

    std::string_view flag {argv[1]};

    if (flag == "state") {
        stream.printf("[WIFI] State: %s\n", toString(state).data());
        return;
    }

    if (flag == "connect") {
        bool registered = request(this);
        if (!registered) stream.println("[WIFI] client list full");
        return;
    }

    if (flag == "disconnect") {
        finish(this);
        return;
    }

    if (flag == "ip") {
        if (state == State::CONNECTED) {
            stream.print("IP: ");
            stream.println(WiFi.localIP());
        } else {
            stream.println("[WIFI] No connection");
        }
        return;
    }

    // rssi
    if (flag == "rssi") {
        if (state == State::CONNECTED) {
            stream.print("RSSI: ");
            stream.println(WiFi.RSSI());
        } else {
            stream.println("[WIFI] No connection");
        }
        return;
    }

    stream.printf("[WIFI] Unknown flag \"%s\"\n", flag.data());
}

void WiFiConnection::init() {
    WiFi.persistent(false);                                // Stores WiFi config in RAM
    WiFi.setAutoReconnect(false);                          // Disables automatic reconnection
    lastConnectionTime = millis() - config::WIFI_RETRY_MS; // Allows first attempt to happen immediately
}

bool WiFiConnection::request(Program* program) {
    // Return true if the program is already registered
    for (size_t i = 0; i < clientCount; ++i) {
        if (clients[i] == program) return true;
    }

    // Return false if space is unavailable
    if (clientCount >= config::WIFI_MAX_CLIENTS) return false;

    // Register the program
    clients[clientCount++] = program;
    return true;
}

void WiFiConnection::finish(Program* program) {
    // Find the index of the program
    for (size_t i = 0; i < clientCount; ++i) {
        if (clients[i] == program) {
            clients[i] = clients[--clientCount]; // Move the last program into the
                                                 // removed-from slot
            return;
        }
    }
}

void WiFiConnection::update() {
    const unsigned long now {millis()};

    if (state == State::NOT_CONNECTED) { // Retry only if clients are waiting
        if (clientCount > 0) {           // Retry only past retry window
            if (now - lastConnectionTime >= config::WIFI_RETRY_MS) {
                retry();
                stream.println("[WIFI] Connecting...");
            }
        }
        return;
    }

    else if (state == State::CONNECTING) {
        // Connection successful
        if (WiFi.status() == WL_CONNECTED) {
            stream.println("[WIFI] Connected");
            state = State::CONNECTED;
            return;
        }

        // No more clients
        if (clientCount == 0) {
            disconnect();
            return;
        }

        // Connected timed out
        if (now - connectionStartTime >= config::WIFI_TIMEOUT_MS) {
            timeout();
            stream.println("[WIFI] Connection attempt timed out");
            return;
        }

    }

    else if (state == State::CONNECTED) {
        // Connection broken
        if (WiFi.status() != WL_CONNECTED) {
            stream.println("[WIFI] Connection lost");
            state = State::NOT_CONNECTED;
            return;
        }

        // No more clients
        if (clientCount == 0) {
            disconnect(); // silent
            stream.println("[WIFI] Disconnected");
            return;
        }
    }
}

WiFiConnection::State WiFiConnection::getState() const {
    return state;
}
