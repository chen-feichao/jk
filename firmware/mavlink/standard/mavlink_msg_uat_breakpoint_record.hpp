// MESSAGE UAT_BREAKPOINT_RECORD support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_BREAKPOINT_RECORD message
 *
 * record mission break point send to gcs during the return process if the task has not been completed,until receive IDENTIFY_BREAKPOINT 
 */
struct UAT_BREAKPOINT_RECORD : mavlink::Message {
    static constexpr msgid_t MSG_ID = 191;
    static constexpr size_t LENGTH = 18;
    static constexpr size_t MIN_LENGTH = 18;
    static constexpr uint8_t CRC_EXTRA = 162;
    static constexpr auto NAME = "UAT_BREAKPOINT_RECORD";


    int32_t breakpoint_lat; /*<  latitude in degrees * 10^7  */
    int32_t breakpoint_lon; /*<  longitude in degrees * 10^7  */
    int16_t breakpoint_alt; /*<  alt meter * 10^2 */
    uint16_t mission_index; /*<   */
    int16_t reserve1; /*<   */
    int16_t reserve2; /*<   */
    int16_t reserve3; /*<   */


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
        ss << "  breakpoint_lat: " << breakpoint_lat << std::endl;
        ss << "  breakpoint_lon: " << breakpoint_lon << std::endl;
        ss << "  breakpoint_alt: " << breakpoint_alt << std::endl;
        ss << "  mission_index: " << mission_index << std::endl;
        ss << "  reserve1: " << reserve1 << std::endl;
        ss << "  reserve2: " << reserve2 << std::endl;
        ss << "  reserve3: " << reserve3 << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << breakpoint_lat;                // offset: 0
        map << breakpoint_lon;                // offset: 4
        map << breakpoint_alt;                // offset: 8
        map << mission_index;                 // offset: 10
        map << reserve1;                      // offset: 12
        map << reserve2;                      // offset: 14
        map << reserve3;                      // offset: 16
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> breakpoint_lat;                // offset: 0
        map >> breakpoint_lon;                // offset: 4
        map >> breakpoint_alt;                // offset: 8
        map >> mission_index;                 // offset: 10
        map >> reserve1;                      // offset: 12
        map >> reserve2;                      // offset: 14
        map >> reserve3;                      // offset: 16
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
