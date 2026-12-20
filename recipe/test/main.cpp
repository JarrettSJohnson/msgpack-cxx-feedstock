#include <msgpack.hpp>

#include <boost/optional.hpp>

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> in{"Hello", "MessagePack"};
    boost::optional<int> opt_in(42);

    std::stringstream buffer;
    msgpack::pack(buffer, in);
    msgpack::pack(buffer, opt_in);
    const std::string data = buffer.str();

    std::size_t offset = 0;
    msgpack::object_handle oh = msgpack::unpack(data.data(), data.size(), offset);
    std::vector<std::string> out = oh.get().as<std::vector<std::string> >();
    oh = msgpack::unpack(data.data(), data.size(), offset);
    boost::optional<int> opt_out = oh.get().as<boost::optional<int> >();

    if (out != in || !opt_out || *opt_out != 42) {
        std::cerr << "round trip failed" << std::endl;
        return 1;
    }
    std::cout << "round trip ok" << std::endl;
    return 0;
}
