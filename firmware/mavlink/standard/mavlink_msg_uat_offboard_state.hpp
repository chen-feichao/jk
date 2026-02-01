// MESSAGE UAT_OFFBOARD_STATE support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_OFFBOARD_STATE message
 *
 * offboard module state (temperature or cpu load..)
 */
struct UAT_OFFBOARD_STATE : mavlink::Message {
    static constexpr msgid_t MSG_ID = 190;
    static constexpr size_t LENGTH = 3;
    static constexpr size_t MIN_LENGTH = 3;
    static constexpr uint8_t CRC_EXTRA = 111;
    static constexpr auto NAME = "UAT_OFFBOARD_STATE";


    int8_t temperature; /*<  temperature */
    int16_t cpuload; /*<  Empty  */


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
        ss << "  temperature: " << +temperature << std::endl;
        ss << "  cpuload: " << cpuload << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << cpuload;                       // offset: 0
        map << temperature;                   // offset: 2
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> cpuload;                       // offset: 0
        map >> temperature;                   // offset: 2
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
