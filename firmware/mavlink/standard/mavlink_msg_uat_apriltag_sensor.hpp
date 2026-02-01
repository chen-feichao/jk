// MESSAGE UAT_APRILTAG_SENSOR support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_APRILTAG_SENSOR message
 *
 *  apriltag or other sign recognize for precland function
 */
struct UAT_APRILTAG_SENSOR : mavlink::Message {
    static constexpr msgid_t MSG_ID = 188;
    static constexpr size_t LENGTH = 12;
    static constexpr size_t MIN_LENGTH = 12;
    static constexpr uint8_t CRC_EXTRA = 187;
    static constexpr auto NAME = "UAT_APRILTAG_SENSOR";


    uint8_t sensor_type; /*<  bitmask[7:0] valid is true */
    int16_t theta_x; /*< [radE2] theta is the angle between target and the vehicle along the vehicle body x-axis */
    int16_t theta_y; /*< [radE2] theta is the angle between target and the vehicle along the vehicle body y-axis */
    uint8_t dis_vaild; /*<   true if the distance offset is valid */
    int16_t dis_x; /*<   the distance between target and the vehicle along the vehicle body x-axis  */
    int16_t dis_y; /*<   the distance between target and the vehicle along the vehicle body y-axis  */
    int16_t offset_yaw; /*<   Euler yaw angle between vehicle head relative to tag positive direction  */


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
        ss << "  sensor_type: " << +sensor_type << std::endl;
        ss << "  theta_x: " << theta_x << std::endl;
        ss << "  theta_y: " << theta_y << std::endl;
        ss << "  dis_vaild: " << +dis_vaild << std::endl;
        ss << "  dis_x: " << dis_x << std::endl;
        ss << "  dis_y: " << dis_y << std::endl;
        ss << "  offset_yaw: " << offset_yaw << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << theta_x;                       // offset: 0
        map << theta_y;                       // offset: 2
        map << dis_x;                         // offset: 4
        map << dis_y;                         // offset: 6
        map << offset_yaw;                    // offset: 8
        map << sensor_type;                   // offset: 10
        map << dis_vaild;                     // offset: 11
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> theta_x;                       // offset: 0
        map >> theta_y;                       // offset: 2
        map >> dis_x;                         // offset: 4
        map >> dis_y;                         // offset: 6
        map >> offset_yaw;                    // offset: 8
        map >> sensor_type;                   // offset: 10
        map >> dis_vaild;                     // offset: 11
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
