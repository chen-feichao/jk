// MESSAGE UAT_CAMERA_STATUS support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_CAMERA_STATUS message
 *
 * camera status to gcs 
 */
struct UAT_CAMERA_STATUS : mavlink::Message {
    static constexpr msgid_t MSG_ID = 193;
    static constexpr size_t LENGTH = 18;
    static constexpr size_t MIN_LENGTH = 18;
    static constexpr uint8_t CRC_EXTRA = 52;
    static constexpr auto NAME = "UAT_CAMERA_STATUS";


    uint8_t visible_state; /*<  bit[0]:output enable/disable  */
    uint8_t ir_state; /*<  bit[0]:output enable/disable bit[1:7]:enum IR_PALETTES */
    uint8_t laser_state; /*<  bit[0]:output enable/disable  */
    uint16_t visible_zoom; /*<  visible zoom number * 10  */
    uint16_t ir_zoom; /*<  ir zoom number * 10  */
    uint16_t laser_distance; /*<  distance unit:m  */
    uint8_t camera_state; /*<  bit[0]:recording bit[1:3] stream_type  */
    int32_t target_lon_deg_1e7; /*<   */
    int32_t target_lat_deg_1e7; /*<   */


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
        ss << "  visible_state: " << +visible_state << std::endl;
        ss << "  ir_state: " << +ir_state << std::endl;
        ss << "  laser_state: " << +laser_state << std::endl;
        ss << "  visible_zoom: " << visible_zoom << std::endl;
        ss << "  ir_zoom: " << ir_zoom << std::endl;
        ss << "  laser_distance: " << laser_distance << std::endl;
        ss << "  camera_state: " << +camera_state << std::endl;
        ss << "  target_lon_deg_1e7: " << target_lon_deg_1e7 << std::endl;
        ss << "  target_lat_deg_1e7: " << target_lat_deg_1e7 << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << target_lon_deg_1e7;            // offset: 0
        map << target_lat_deg_1e7;            // offset: 4
        map << visible_zoom;                  // offset: 8
        map << ir_zoom;                       // offset: 10
        map << laser_distance;                // offset: 12
        map << visible_state;                 // offset: 14
        map << ir_state;                      // offset: 15
        map << laser_state;                   // offset: 16
        map << camera_state;                  // offset: 17
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> target_lon_deg_1e7;            // offset: 0
        map >> target_lat_deg_1e7;            // offset: 4
        map >> visible_zoom;                  // offset: 8
        map >> ir_zoom;                       // offset: 10
        map >> laser_distance;                // offset: 12
        map >> visible_state;                 // offset: 14
        map >> ir_state;                      // offset: 15
        map >> laser_state;                   // offset: 16
        map >> camera_state;                  // offset: 17
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
