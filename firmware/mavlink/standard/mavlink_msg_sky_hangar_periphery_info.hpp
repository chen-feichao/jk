// MESSAGE SKY_HANGAR_PERIPHERY_INFO support class

#pragma once

namespace mavlink {
namespace standard {
namespace msg {

/**
 * @brief SKY_HANGAR_PERIPHERY_INFO message
 *
 * 机库周边环境信息（雨量、风、光照、温湿度、气压等）
 */
struct SKY_HANGAR_PERIPHERY_INFO : mavlink::Message {
    static constexpr msgid_t MSG_ID = 10000;
    static constexpr size_t LENGTH = 40;
    static constexpr size_t MIN_LENGTH = 40;
    static constexpr uint8_t CRC_EXTRA = 102;
    static constexpr auto NAME = "SKY_HANGAR_PERIPHERY_INFO";


    float rainfall; /*<   */
    float wind_speed; /*<   */
    float wind_direction; /*<   */
    float uv_intensity; /*<   */
    float light_intensity; /*<   */
    float outdoor_temperature; /*<   */
    float indoor_temperature; /*<   */
    float indoor_humidity; /*<   */
    float outdoor_humidity; /*<   */
    float pressure; /*<   */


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
        ss << "  rainfall: " << rainfall << std::endl;
        ss << "  wind_speed: " << wind_speed << std::endl;
        ss << "  wind_direction: " << wind_direction << std::endl;
        ss << "  uv_intensity: " << uv_intensity << std::endl;
        ss << "  light_intensity: " << light_intensity << std::endl;
        ss << "  outdoor_temperature: " << outdoor_temperature << std::endl;
        ss << "  indoor_temperature: " << indoor_temperature << std::endl;
        ss << "  indoor_humidity: " << indoor_humidity << std::endl;
        ss << "  outdoor_humidity: " << outdoor_humidity << std::endl;
        ss << "  pressure: " << pressure << std::endl;

        return ss.str();
    }

    inline void serialize(mavlink::MsgMap &map) const override
    {
        map.reset(MSG_ID, LENGTH);

        map << rainfall;                      // offset: 0
        map << wind_speed;                    // offset: 4
        map << wind_direction;                // offset: 8
        map << uv_intensity;                  // offset: 12
        map << light_intensity;               // offset: 16
        map << outdoor_temperature;           // offset: 20
        map << indoor_temperature;            // offset: 24
        map << indoor_humidity;               // offset: 28
        map << outdoor_humidity;              // offset: 32
        map << pressure;                      // offset: 36
    }

    inline void deserialize(mavlink::MsgMap &map) override
    {
        map >> rainfall;                      // offset: 0
        map >> wind_speed;                    // offset: 4
        map >> wind_direction;                // offset: 8
        map >> uv_intensity;                  // offset: 12
        map >> light_intensity;               // offset: 16
        map >> outdoor_temperature;           // offset: 20
        map >> indoor_temperature;            // offset: 24
        map >> indoor_humidity;               // offset: 28
        map >> outdoor_humidity;              // offset: 32
        map >> pressure;                      // offset: 36
    }
};

} // namespace msg
} // namespace standard
} // namespace mavlink
