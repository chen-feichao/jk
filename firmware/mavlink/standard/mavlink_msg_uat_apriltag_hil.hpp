// MESSAGE UAT_APRILTAG_HIL support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_APRILTAG_HIL message
 *
 * 
 */
struct UAT_APRILTAG_HIL : mavlink::Message {
    static constexpr msgid_t MSG_ID = 889;
    static constexpr size_t LENGTH = 24;
    static constexpr size_t MIN_LENGTH = 24;
    static constexpr uint8_t CRC_EXTRA = 62;
    static constexpr auto NAME = "UAT_APRILTAG_HIL";


    float position_x; /*<   */
    float position_y; /*<   */
    float position_z; /*<   */
    float roll; /*<   */
    float pitch; /*<   */
    float yaw; /*<   */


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
        ss << "  position_x: " << position_x << std::endl;
        ss << "  position_y: " << position_y << std::endl;
        ss << "  position_z: " << position_z << std::endl;
        ss << "  roll: " << roll << std::endl;
        ss << "  pitch: " << pitch << std::endl;
        ss << "  yaw: " << yaw << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << position_x;                    // offset: 0
        map << position_y;                    // offset: 4
        map << position_z;                    // offset: 8
        map << roll;                          // offset: 12
        map << pitch;                         // offset: 16
        map << yaw;                           // offset: 20
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> position_x;                    // offset: 0
        map >> position_y;                    // offset: 4
        map >> position_z;                    // offset: 8
        map >> roll;                          // offset: 12
        map >> pitch;                         // offset: 16
        map >> yaw;                           // offset: 20
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
