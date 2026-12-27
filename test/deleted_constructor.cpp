#include <circular_buffer.hpp>
#include <atomic>
#include <utility>
#include "trivial_types.hpp"

int main()
{
#if defined(COPY_ATOMIC) || defined(MOVE_ATOMIC)
    using element = std::atomic<int>;
#elif defined(COPY_MOVE_ONLY)
    using element = move_only_trivial;
#elif defined(MOVE_COPY_ONLY)
    using element = copy_only_trivial;
#endif

    jm::circular_buffer<element, 4> source;
    source.emplace_back(1);
#if defined(COPY_ATOMIC) || defined(COPY_MOVE_ONLY)
    auto copy = source;
#else
    auto moved = std::move(source);
#endif
}
