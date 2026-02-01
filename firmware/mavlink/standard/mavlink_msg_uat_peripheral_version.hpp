// MESSAGE UAT_PERIPHERAL_VERSION support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_PERIPHERAL_VERSION message
 *
 * 
 */
struct UAT_PERIPHERAL_VERSION : mavlink::Message {
    static constexpr msgid_t MSG_ID = 229;
    static constexpr size_t LENGTH = 38;
    static constexpr size_t MIN_LENGTH = 38;
    static constexpr uint8_t CRC_EXTRA = 153;
    static constexpr auto NAME = "UAT_PERIPHERAL_VERSION";


    uint32_t device_type; /*<   */
    uint32_t device_id; /*<   */
    uint32_t firmware_version; /*<   */
    uint32_t firmware_git_hash; /*<   */
    uint32_t hardware_version; /*<   */
    std::array<uint8_t, 18> uid; /*<  Unique device ID by hardware */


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
        ss << "  device_type: " << device_type << std::endl;
        ss << "  device_id: " << device_id << std::endl;
        ss << "  firmware_version: " << firmware_version << std::endl;
        ss << "  firmware_git_hash: " << firmware_git_hash << std::endl;
        ss << "  hardware_version: " << hardware_version << std::endl;
        ss << "  uid: [" << to_string(uid) << "]" << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << device_type;                   // offset: 0
        map << device_id;                     // offset: 4
        map << firmware_version;              // offset: 8
        map << firmware_git_hash;             // offset: 12
        map << hardware_version;              // offset: 16
        map << uid;                           // offset: 20
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> device_type;                   // offset: 0
        map >> device_id;                     // offset: 4
        map >> firmware_version;              // offset: 8
        map >> firmware_git_hash;             // offset: 12
        map >> hardware_version;              // offset: 16
        map >> uid;                           // offset: 20
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
