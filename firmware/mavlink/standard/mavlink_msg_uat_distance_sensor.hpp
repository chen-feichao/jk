// MESSAGE UAT_DISTANCE_SENSOR support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_DISTANCE_SENSOR message
 *
 *  distance sensor data use between ros autopilot gcs
 */
struct UAT_DISTANCE_SENSOR : mavlink::Message {
    static constexpr msgid_t MSG_ID = 187;
    static constexpr size_t LENGTH = 22;
    static constexpr size_t MIN_LENGTH = 22;
    static constexpr uint8_t CRC_EXTRA = 200;
    static constexpr auto NAME = "UAT_DISTANCE_SENSOR";


    uint8_t bitmask_hor; /*<  bitmask[7:0] valid is true */
    std::array<uint16_t, 8> dis_hor; /*<  Positive direction of x-axis is sector[0],each sector is 45 deg */
    uint8_t bitmask_ver; /*<   bitmask[1:0] valid is true   */
    std::array<uint16_t, 2> dis_ver; /*<   down direction is sector[0]  */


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
        ss << "  bitmask_hor: " << +bitmask_hor << std::endl;
        ss << "  dis_hor: [" << to_string(dis_hor) << "]" << std::endl;
        ss << "  bitmask_ver: " << +bitmask_ver << std::endl;
        ss << "  dis_ver: [" << to_string(dis_ver) << "]" << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << dis_hor;                       // offset: 0
        map << dis_ver;                       // offset: 16
        map << bitmask_hor;                   // offset: 20
        map << bitmask_ver;                   // offset: 21
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> dis_hor;                       // offset: 0
        map >> dis_ver;                       // offset: 16
        map >> bitmask_hor;                   // offset: 20
        map >> bitmask_ver;                   // offset: 21
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
