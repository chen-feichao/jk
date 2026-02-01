// MESSAGE UAT_SYS_STATUS support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_SYS_STATUS message
 *
 * The system's state.
 */
struct UAT_SYS_STATUS : mavlink::Message {
    static constexpr msgid_t MSG_ID = 197;
    static constexpr size_t LENGTH = 32;
    static constexpr size_t MIN_LENGTH = 32;
    static constexpr uint8_t CRC_EXTRA = 82;
    static constexpr auto NAME = "UAT_SYS_STATUS";


    uint64_t event_code1; /*<  A bit represents a message. */
    uint64_t event_code2; /*<  A bit represents a message. */
    uint64_t event_code3; /*<  A bit represents a message. */
    uint64_t event_code4; /*<  A bit represents a message. */


    inline std::string get_name(void) const override
    {
            return NAME;
    }

    inline Info get_message_info(void) const override
    {
            return { MSG_ID, LENGTH, MIN_LENGTH, CRC_EXTRA };
    }

    inline std::string to_yaml(void) const override
    {
        std::stringstream ss;

        ss << NAME << ":" << std::endl;
        ss << "  event_code1: " << event_code1 << std::endl;
        ss << "  event_code2: " << event_code2 << std::endl;
        ss << "  event_code3: " << event_code3 << std::endl;
        ss << "  event_code4: " << event_code4 << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << event_code1;                   // offset: 0
        map << event_code2;                   // offset: 8
        map << event_code3;                   // offset: 16
        map << event_code4;                   // offset: 24
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> event_code1;                   // offset: 0
        map >> event_code2;                   // offset: 8
        map >> event_code3;                   // offset: 16
        map >> event_code4;                   // offset: 24
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
