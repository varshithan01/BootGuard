#include "core.hpp"
#include <cassert>
#include <iostream>
int main() {
    assert(bg::sha256("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    assert(bg::extend("a", "x") != bg::extend("b", "x"));
    assert(bg::field("{\"Model\": \"Mock\"}", "Model") == "Mock");
    assert(!bg::field("{}", "Model"));
    assert(bg::secureBoot(std::string("\0\0\0\0\1", 5)) == "enabled");
    assert(bg::secureBoot(std::string("\0\0\0\0\0", 5)) == "disabled");
    assert(bg::secureBoot(std::nullopt) == "unknown");
    std::cout << "all tests passed\n";
}
