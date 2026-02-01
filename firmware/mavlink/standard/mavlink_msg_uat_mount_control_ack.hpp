// MESSAGE UAT_MOUNT_CONTROL_ACK support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_MOUNT_CONTROL_ACK message
 *
 * UAT_MOUNT_CONTROL_ACK
 */
struct UAT_MOUNT_CONTROL_ACK : mavlink::Message {
    static constexpr msgid_t MSG_ID = 183;
    static constexpr size_t LENGTH = 34;
    static constexpr size_t MIN_LENGTH = 34;
    static constexpr uint8_t CRC_EXTRA = 218;
    static constexpr auto NAME = "UAT_MOUNT_CONTROL_ACK";


    uint32_t device_id; /*<  payload id */
    uint16_t command; /*<  Empty  */
    int32_t param1; /*<  Empty  */
    int32_t param2; /*<  Empty  */
    int32_t param3; /*<  Empty  */
    float param4; /*<  Empty  */
    float param5; /*<  Empty  */
    float param6; /*<  Empty  */
    float param7; /*<  Empty  */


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
        ss << "  command: " << command << std::endl;
        ss << "  param1: " << param1 << std::endl;
        ss << "  param2: " << param2 << std::endl;
        ss << "  param3: " << param3 << std::endl;
        ss << "  param4: " << param4 << std::endl;
        ss << "  param5: " << param5 << std::endl;
        ss << "  param6: " << param6 << std::endl;
        ss << "  param7: " << param7 << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << device_id;                     // offset: 0
        map << param1;                        // offset: 4
        map << param2;                        // offset: 8
        map << param3;                        // offset: 12
        map << param4;                        // offset: 16
        map << param5;                        // offset: 20
        map << param6;                        // offset: 24
        map << param7;                        // offset: 28
        map << command;                       // offset: 32
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> device_id;                     // offset: 0
        map >> param1;                        // offset: 4
        map >> param2;                        // offset: 8
        map >> param3;                        // offset: 12
        map >> param4;                        // offset: 16
        map >> param5;                        // offset: 20
        map >> param6;                        // offset: 24
        map >> param7;                        // offset: 28
        map >> command;                       // offset: 32
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
