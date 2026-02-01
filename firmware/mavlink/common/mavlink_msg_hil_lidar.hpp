// MESSAGE HIL_LIDAR support class

#pragma once

namespace mavlink {
namespace common {
namespace msg {

/**
 * @brief HIL_LIDAR message
 *
 * lidar data from airsim
 */
struct HIL_LIDAR : mavlink::Message {
    static constexpr msgid_t MSG_ID = 90;
    static constexpr size_t LENGTH = 72;
    static constexpr size_t MIN_LENGTH = 72;
    static constexpr uint8_t CRC_EXTRA = 109;
    static constexpr auto NAME = "HIL_LIDAR";


    std::array<uint16_t, 36> distance; /*< [cm] Distance */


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
        ss << "  distance: [" << to_string(distance) << "]" << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << distance;                      // offset: 0
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> distance;                      // offset: 0
    }
};

} // namespace msg
} // namespace common
} // namespace mavlink
