// MESSAGE UAT_TRACK_STATUS support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_TRACK_STATUS message
 *
 *  recognize and track state
 */
struct UAT_TRACK_STATUS : mavlink::Message {
    static constexpr msgid_t MSG_ID = 186;
    static constexpr size_t LENGTH = 38;
    static constexpr size_t MIN_LENGTH = 38;
    static constexpr uint8_t CRC_EXTRA = 235;
    static constexpr auto NAME = "UAT_TRACK_STATUS";


    uint32_t device_id; /*<  payload id */
    uint8_t target_id; /*<   */
    uint8_t track_state; /*<   enum AITRACK_STATE  */
    uint8_t track_source; /*<   enum AITRACK_SOURCE  */
    uint8_t rec_type; /*<   */
    float rec_confidence; /*<   */
    float rectangle_x1; /*<  empty  */
    float rectangle_y1; /*<  empty  */
    float rectangle_x2; /*<  empty  */
    float rectangle_y2; /*<  empty  */
    int32_t latitude; /*<  latitude in degrees * 10^7  */
    int32_t longitude; /*<  longitude in degrees * 10^7  */
    int16_t alt; /*<  alt meter * 10^2 */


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
        ss << "  target_id: " << +target_id << std::endl;
        ss << "  track_state: " << +track_state << std::endl;
        ss << "  track_source: " << +track_source << std::endl;
        ss << "  rec_type: " << +rec_type << std::endl;
        ss << "  rec_confidence: " << rec_confidence << std::endl;
        ss << "  rectangle_x1: " << rectangle_x1 << std::endl;
        ss << "  rectangle_y1: " << rectangle_y1 << std::endl;
        ss << "  rectangle_x2: " << rectangle_x2 << std::endl;
        ss << "  rectangle_y2: " << rectangle_y2 << std::endl;
        ss << "  latitude: " << latitude << std::endl;
        ss << "  longitude: " << longitude << std::endl;
        ss << "  alt: " << alt << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << device_id;                     // offset: 0
        map << rec_confidence;                // offset: 4
        map << rectangle_x1;                  // offset: 8
        map << rectangle_y1;                  // offset: 12
        map << rectangle_x2;                  // offset: 16
        map << rectangle_y2;                  // offset: 20
        map << latitude;                      // offset: 24
        map << longitude;                     // offset: 28
        map << alt;                           // offset: 32
        map << target_id;                     // offset: 34
        map << track_state;                   // offset: 35
        map << track_source;                  // offset: 36
        map << rec_type;                      // offset: 37
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> device_id;                     // offset: 0
        map >> rec_confidence;                // offset: 4
        map >> rectangle_x1;                  // offset: 8
        map >> rectangle_y1;                  // offset: 12
        map >> rectangle_x2;                  // offset: 16
        map >> rectangle_y2;                  // offset: 20
        map >> latitude;                      // offset: 24
        map >> longitude;                     // offset: 28
        map >> alt;                           // offset: 32
        map >> target_id;                     // offset: 34
        map >> track_state;                   // offset: 35
        map >> track_source;                  // offset: 36
        map >> rec_type;                      // offset: 37
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
