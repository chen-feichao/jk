// MESSAGE UAT_BATTERY_STATUS support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief UAT_BATTERY_STATUS message
 *
 * UAT_BATTERY_STATUS
 */
struct UAT_BATTERY_STATUS : mavlink::Message {
    static constexpr msgid_t MSG_ID = 196;
    static constexpr size_t LENGTH = 47;
    static constexpr size_t MIN_LENGTH = 47;
    static constexpr uint8_t CRC_EXTRA = 130;
    static constexpr auto NAME = "UAT_BATTERY_STATUS";


    uint32_t device_id; /*<  Battery ID */
    uint16_t state; /*<   bitmask of battery state */
    uint8_t health; /*< [%]   */
    uint16_t voltage_battery; /*< [mV] Battery voltage */
    int16_t current_battery; /*< [mA] Battery current */
    int8_t battery_remaining; /*< [%] Battery energy remaining */
    uint32_t time_remaining; /*< [s] Remaining battery time */
    int8_t temperature; /*< [cdegC] Battery energy remaining */
    uint16_t cycle_count; /*<  Charge/discharge cycle count. UINT16_MAX: field not provided. */
    std::array<uint16_t, 14> voltages; /*< [mV] Battery voltage of cells 1 to 14 */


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
        ss << "  state: " << state << std::endl;
        ss << "  health: " << +health << std::endl;
        ss << "  voltage_battery: " << voltage_battery << std::endl;
        ss << "  current_battery: " << current_battery << std::endl;
        ss << "  battery_remaining: " << +battery_remaining << std::endl;
        ss << "  time_remaining: " << time_remaining << std::endl;
        ss << "  temperature: " << +temperature << std::endl;
        ss << "  cycle_count: " << cycle_count << std::endl;
        ss << "  voltages: [" << to_string(voltages) << "]" << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << device_id;                     // offset: 0
        map << time_remaining;                // offset: 4
        map << state;                         // offset: 8
        map << voltage_battery;               // offset: 10
        map << current_battery;               // offset: 12
        map << cycle_count;                   // offset: 14
        map << voltages;                      // offset: 16
        map << health;                        // offset: 44
        map << battery_remaining;             // offset: 45
        map << temperature;                   // offset: 46
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> device_id;                     // offset: 0
        map >> time_remaining;                // offset: 4
        map >> state;                         // offset: 8
        map >> voltage_battery;               // offset: 10
        map >> current_battery;               // offset: 12
        map >> cycle_count;                   // offset: 14
        map >> voltages;                      // offset: 16
        map >> health;                        // offset: 44
        map >> battery_remaining;             // offset: 45
        map >> temperature;                   // offset: 46
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
