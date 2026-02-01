// MESSAGE UAT_UPGRADE_CMD support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_UPGRADE_CMD message
 *
 * 
 */
struct UAT_UPGRADE_CMD : mavlink::Message {
    static constexpr msgid_t MSG_ID = 228;
    static constexpr size_t LENGTH = 13;
    static constexpr size_t MIN_LENGTH = 13;
    static constexpr uint8_t CRC_EXTRA = 114;
    static constexpr auto NAME = "UAT_UPGRADE_CMD";


    uint32_t gcs_security_key; /*<   */
    uint32_t device_security_key; /*<   */
    uint8_t cmd_type; /*<   */
    uint32_t value; /*<   */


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
        ss << "  gcs_security_key: " << gcs_security_key << std::endl;
        ss << "  device_security_key: " << device_security_key << std::endl;
        ss << "  cmd_type: " << +cmd_type << std::endl;
        ss << "  value: " << value << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << gcs_security_key;              // offset: 0
        map << device_security_key;           // offset: 4
        map << value;                         // offset: 8
        map << cmd_type;                      // offset: 12
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> gcs_security_key;              // offset: 0
        map >> device_security_key;           // offset: 4
        map >> value;                         // offset: 8
        map >> cmd_type;                      // offset: 12
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
