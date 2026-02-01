// MESSAGE UAT_MAV2UAVCAN support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_MAV2UAVCAN message
 *
 * GCS mavlink to UAVCAN
 */
struct UAT_MAV2UAVCAN : mavlink::Message {
    static constexpr msgid_t MSG_ID = 180;
    static constexpr size_t LENGTH = 81;
    static constexpr size_t MIN_LENGTH = 81;
    static constexpr uint8_t CRC_EXTRA = 142;
    static constexpr auto NAME = "UAT_MAV2UAVCAN";


    std::array<uint32_t, 4> device_id; /*<  target payload id */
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
        ss << "  device_id: [" << to_string(device_id) << "]" << std::endl;
        ss << "  valid_len: " << +valid_len << std::endl;
        ss << "  buf: [" << to_string(buf) << "]" << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << device_id;                     // offset: 0
        map << valid_len;                     // offset: 16
        map << buf;                           // offset: 17
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> device_id;                     // offset: 0
        map >> valid_len;                     // offset: 16
        map >> buf;                           // offset: 17
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
