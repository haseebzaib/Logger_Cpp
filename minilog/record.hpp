/**
 * A record is a one log entry stored inside the ring buffer
 * our pipeline looks like following
 * producer(log_call) -> write record into ring buffer -> consumer(flush) -> sink_output
 *
 * This file defines the format of one stored log entry
 */

#include "cstdint"
#include "string_view"
#include "level.hpp"
#include "cstddef"

namespace minilog
{

    enum class RecordType : uint8_t
    {
        normal,
        wrap,
    };

    struct RecordHeader
    {
        uint32_t timestamp;
        uint16_t reserved_bytes; // size of whole record
        uint16_t committed_len;  // this means if this record is ready to be printed
        uint16_t module;
        uint8_t lvl;
        uint8_t type;
    };

    inline constexpr std::size_t RecordHeaderSize = sizeof(RecordHeader);

    struct RecordView
    {
        uint32_t timestamp;
        uint16_t module;
        minilog::level lvl;
        std::string_view message;
    };

    inline constexpr std::size_t RecordViewSize = sizeof(RecordView);

    constexpr minilog::level to_level(uint8_t lvl)
    {
        return static_cast<minilog::level>(lvl);
    }

    constexpr uint8_t to_u8lvl(minilog::level lvl)
    {
        return static_cast<uint8_t>(lvl);
    }

    constexpr RecordType to_type(uint8_t type)
    {
        return static_cast<RecordType>(type);
    }

    constexpr uint8_t to_u8type(RecordType type)
    {
        return static_cast<uint8_t>(type);
    }

}