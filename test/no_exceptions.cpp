#include <circular_buffer.hpp>
#include <string>
#include <utility>

int main()
{
    using buffer = jm::circular_buffer<std::string, 4>;
    buffer source;
    for(char c = 'a'; c <= 'e'; ++c)
        source.emplace_back(64, c);

    buffer copy(source);
    buffer moved(std::move(copy));
    copy = moved;
    source = std::move(copy);

    char expected = 'b';
    for(const auto& value : source)
        if(value != std::string(64, expected++))
            return 1;
    return source.size() == 4 ? 0 : 1;
}
