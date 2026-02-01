// MESSAGE UAT_MOUNT_STATUS support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_MOUNT_STATUS message
 *
 *  send mount status in fix frequency
 */
struct UAT_MOUNT_STATUS : mavlink::Message {
    static constexpr msgid_t MSG_ID = 184;
    static constexpr size_t LENGTH = 11;
    static constexpr size_t MIN_LENGTH = 11;
    static constexpr uint8_t CRC_EXTRA = 60;
    static constexpr auto NAME = "UAT_MOUNT_STATUS";


    uint32_t device_id; /*<  payload id */
    int16_t pitch; /*<  Empty  */
    int16_t roll; /*<  Empty  */
    int16_t yaw; /*<  Empty  */
    uint8_t mount_mode; /*<  reference enum UAT_MOUNT_MODE  */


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
        ss << "  pitch: " << pitch << std::endl;
        ss << "  roll: " << roll << std::endl;
        ss << "  yaw: " << yaw << std::endl;
        ss << "  mount_mode: " << +mount_mode << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << device_id;                     // offset: 0
        map << pitch;                         // offset: 4
        map << roll;                          // offset: 6
        map << yaw;                           // offset: 8
        map << mount_mode;                    // offset: 10
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> device_id;                     // offset: 0
        map >> pitch;                         // offset: 4
        map >> roll;                          // offset: 6
        map >> yaw;                           // offset: 8
        map >> mount_mode;                    // offset: 10
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
