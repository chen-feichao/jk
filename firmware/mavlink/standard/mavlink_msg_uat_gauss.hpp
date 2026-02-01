// MESSAGE UAT_GAUSS support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_GAUSS message
 *
 * gauss projected coordinate unit:cm 
 */
struct UAT_GAUSS : mavlink::Message {
    static constexpr msgid_t MSG_ID = 194;
    static constexpr size_t LENGTH = 19;
    static constexpr size_t MIN_LENGTH = 19;
    static constexpr uint8_t CRC_EXTRA = 84;
    static constexpr auto NAME = "UAT_GAUSS";


    uint8_t bitmask_hor; /*<  bit[0]:vehicle_pos  bit[1]:target_pos */
    int8_t vehicle_deg6_zoom; /*<  vehicle_deg6_zoom x */
    int32_t vehilce_x; /*<  projection x */
    int32_t vehilce_y; /*<  projection y  */
    int8_t target_deg6_zoom; /*<  target_deg6_zoom x */
    int32_t target_x; /*<  projection x */
    int32_t target_y; /*<  projection y  */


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
        ss << "  vehicle_deg6_zoom: " << +vehicle_deg6_zoom << std::endl;
        ss << "  vehilce_x: " << vehilce_x << std::endl;
        ss << "  vehilce_y: " << vehilce_y << std::endl;
        ss << "  target_deg6_zoom: " << +target_deg6_zoom << std::endl;
        ss << "  target_x: " << target_x << std::endl;
        ss << "  target_y: " << target_y << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << vehilce_x;                     // offset: 0
        map << vehilce_y;                     // offset: 4
        map << target_x;                      // offset: 8
        map << target_y;                      // offset: 12
        map << bitmask_hor;                   // offset: 16
        map << vehicle_deg6_zoom;             // offset: 17
        map << target_deg6_zoom;              // offset: 18
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> vehilce_x;                     // offset: 0
        map >> vehilce_y;                     // offset: 4
        map >> target_x;                      // offset: 8
        map >> target_y;                      // offset: 12
        map >> bitmask_hor;                   // offset: 16
        map >> vehicle_deg6_zoom;             // offset: 17
        map >> target_deg6_zoom;              // offset: 18
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
