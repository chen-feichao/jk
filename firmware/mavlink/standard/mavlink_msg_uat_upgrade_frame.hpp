// MESSAGE UAT_UPGRADE_FRAME support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_UPGRADE_FRAME message
 *
 * 
 */
struct UAT_UPGRADE_FRAME : mavlink::Message {
    static constexpr msgid_t MSG_ID = 226;
    static constexpr size_t LENGTH = 73;
    static constexpr size_t MIN_LENGTH = 73;
    static constexpr uint8_t CRC_EXTRA = 95;
    static constexpr auto NAME = "UAT_UPGRADE_FRAME";


    uint32_t gcs_security_key; /*<   */
    uint32_t device_security_key; /*<   */
    uint8_t vaild_len; /*<   */
    std::array<uint8_t, 64> buffer; /*<   */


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
        ss << "  vaild_len: " << +vaild_len << std::endl;
        ss << "  buffer: [" << to_string(buffer) << "]" << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << gcs_security_key;              // offset: 0
        map << device_security_key;           // offset: 4
        map << vaild_len;                     // offset: 8
        map << buffer;                        // offset: 9
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> gcs_security_key;              // offset: 0
        map >> device_security_key;           // offset: 4
        map >> vaild_len;                     // offset: 8
        map >> buffer;                        // offset: 9
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
