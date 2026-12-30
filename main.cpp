#include "core.hpp"
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <iostream>

// HTTP GET over a POSIX socket to the local mock BMC
static std::optional<std::string> get(int port, const std::string& path) {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0) return std::nullopt;
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
    if (connect(s, reinterpret_cast<sockaddr*>(&a), sizeof a) < 0) { close(s); return std::nullopt; }
    std::string req = "GET " + path + " HTTP/1.0\r\nHost: localhost\r\n\r\n", res;
    send(s, req.data(), req.size(), 0);
    char buf[1024];
    for (ssize_t n; (n = recv(s, buf, sizeof buf, 0)) > 0;) res.append(buf, n);
    close(s);
    auto body = res.find("\r\n\r\n");
    if (res.find(" 200 ") == std::string::npos || body == std::string::npos) return std::nullopt;
    return res.substr(body + 4);
}

int main(int argc, char** argv) {
    if (argc != 3) { std::cerr << "usage: bootguard <firmware-file> <expected-sha256>\n"; return 2; }
    utsname u{};
    uname(&u);
    std::cout << "host: " << u.sysname << " " << u.release << "\n";
    std::cout << "secure boot: " << bg::secureBoot(bg::readFile(
        "/sys/firmware/efi/efivars/SecureBoot-8be4df61-93ca-11d2-aa0d-00e098032b8c")) << "\n";
    auto pcr0 = bg::readFile("/sys/class/tpm/tpm0/pcr-sha256/0");
    std::cout << "tpm pcr0: " << (pcr0 ? *pcr0 : "unavailable\n");

    auto bmc = get(8000, "/redfish/v1/Systems/1");
    if (bmc) std::cout << "bmc model: " << bg::field(*bmc, "Model").value_or("?")
                       << ", power: " << bg::field(*bmc, "PowerState").value_or("?") << "\n";
    else std::cout << "bmc: unreachable\n";

    auto fw = bg::readFile(argv[1]);
    if (!fw) { std::cerr << "cannot read firmware file\n"; return 2; }
    bool ok = bg::sha256(*fw) == argv[2];
    std::cout << "firmware: " << (ok ? "verified" : "REJECTED") << "\n";
    std::cout << "measurement: " << bg::extend(std::string(64, '0'), *fw) << "\n";
    return ok ? 0 : 1;
}
