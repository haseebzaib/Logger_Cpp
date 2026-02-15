#include "cstdint"
#include "string_view"
#include "array"

namespace minilog
{

    enum class level : uint8_t
    {

        trace,
        debug,
        info,
        warn,
        error,
        fatal,
        _count
    };

    constexpr std::string_view to_string(level v)
    {
        constexpr std::array<std::string_view, static_cast<size_t>(level::_count)> names = {
            "Trace", "Debug", "Info", "Warn", "Error", "Fatal"
        };

        const size_t idx = static_cast<uint8_t>(v);

        if (idx < names.size())
        {
            return names[idx];
        }

        return "unknown";
    }

}