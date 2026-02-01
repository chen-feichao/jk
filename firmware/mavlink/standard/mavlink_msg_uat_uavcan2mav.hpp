// MESSAGE UAT_UAVCAN2MAV support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_UAVCAN2MAV message
 *
 * GCS mavlink to UAVCAN
 */
struct UAT_UAVCAN2MAV : mavlink::Message {
    static constexpr msgid_t MSG_ID = 181;
    static constexpr size_t LENGTH = 69;
    static constexpr size_t MIN_LENGTH = 69;
    static constexpr uint8_t CRC_EXTRA = 35;
    static constexpr auto NAME = "UAT_UAVCAN2MAV";


    uint32_t device_id; /*<  payload id */
    uint8_t valid_len; /*<  valid length of buf */
    std::array<uint8_t, 64> buf; /*<  buf */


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
        ss << "  device_id: " << device_id << std::endl;
        ss << "  valid_len: " << +valid_len << std::endl;
        ss << "  buf: [" << to_string(buf) << "]" << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << device_id;                     // offset: 0
        map << valid_len;                     // offset: 4
        map << buf;                           // offset: 5
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> device_id;                     // offset: 0
        map >> valid_len;                     // offset: 4
        map >> buf;                           // offset: 5
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
