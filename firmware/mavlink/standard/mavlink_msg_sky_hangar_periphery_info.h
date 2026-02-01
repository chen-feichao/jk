#pragma once
// MESSAGE SKY_HANGAR_PERIPHERY_INFO PACKING

#define MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO 10000


typedef struct __mavlink_sky_hangar_periphery_info_t {
 float rainfall; /*<  */
 float wind_speed; /*<  */
 float wind_direction; /*<  */
 float uv_intensity; /*<  */
 float light_intensity; /*<  */
 float outdoor_temperature; /*<  */
 float indoor_temperature; /*<  */
 float indoor_humidity; /*<  */
 float outdoor_humidity; /*<  */
 float pressure; /*<  */
} mavlink_sky_hangar_periphery_info_t;

#define MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN 40
#define MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_MIN_LEN 40
#define MAVLINK_MSG_ID_10000_LEN 40
#define MAVLINK_MSG_ID_10000_MIN_LEN 40

#define MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_CRC 102
#define MAVLINK_MSG_ID_10000_CRC 102



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_SKY_HANGAR_PERIPHERY_INFO { \
    10000, \
    "SKY_HANGAR_PERIPHERY_INFO", \
    10, \
    {  { "rainfall", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_sky_hangar_periphery_info_t, rainfall) }, \
         { "wind_speed", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_sky_hangar_periphery_info_t, wind_speed) }, \
         { "wind_direction", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_sky_hangar_periphery_info_t, wind_direction) }, \
         { "uv_intensity", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_sky_hangar_periphery_info_t, uv_intensity) }, \
         { "light_intensity", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_sky_hangar_periphery_info_t, light_intensity) }, \
         { "outdoor_temperature", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_sky_hangar_periphery_info_t, outdoor_temperature) }, \
         { "indoor_temperature", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_sky_hangar_periphery_info_t, indoor_temperature) }, \
         { "indoor_humidity", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_sky_hangar_periphery_info_t, indoor_humidity) }, \
         { "outdoor_humidity", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_sky_hangar_periphery_info_t, outdoor_humidity) }, \
         { "pressure", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_sky_hangar_periphery_info_t, pressure) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_SKY_HANGAR_PERIPHERY_INFO { \
    "SKY_HANGAR_PERIPHERY_INFO", \
    10, \
    {  { "rainfall", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_sky_hangar_periphery_info_t, rainfall) }, \
         { "wind_speed", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_sky_hangar_periphery_info_t, wind_speed) }, \
         { "wind_direction", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_sky_hangar_periphery_info_t, wind_direction) }, \
         { "uv_intensity", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_sky_hangar_periphery_info_t, uv_intensity) }, \
         { "light_intensity", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_sky_hangar_periphery_info_t, light_intensity) }, \
         { "outdoor_temperature", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_sky_hangar_periphery_info_t, outdoor_temperature) }, \
         { "indoor_temperature", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_sky_hangar_periphery_info_t, indoor_temperature) }, \
         { "indoor_humidity", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_sky_hangar_periphery_info_t, indoor_humidity) }, \
         { "outdoor_humidity", NULL, MAVLINK_TYPE_FLOAT, 0, 32, offsetof(mavlink_sky_hangar_periphery_info_t, outdoor_humidity) }, \
         { "pressure", NULL, MAVLINK_TYPE_FLOAT, 0, 36, offsetof(mavlink_sky_hangar_periphery_info_t, pressure) }, \
         } \
}
#endif

/**
 * @brief Pack a sky_hangar_periphery_info message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param rainfall  
 * @param wind_speed  
 * @param wind_direction  
 * @param uv_intensity  
 * @param light_intensity  
 * @param outdoor_temperature  
 * @param indoor_temperature  
 * @param indoor_humidity  
 * @param outdoor_humidity  
 * @param pressure  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_sky_hangar_periphery_info_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               float rainfall, float wind_speed, float wind_direction, float uv_intensity, float light_intensity, float outdoor_temperature, float indoor_temperature, float indoor_humidity, float outdoor_humidity, float pressure)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN];
    _mav_put_float(buf, 0, rainfall);
    _mav_put_float(buf, 4, wind_speed);
    _mav_put_float(buf, 8, wind_direction);
    _mav_put_float(buf, 12, uv_intensity);
    _mav_put_float(buf, 16, light_intensity);
    _mav_put_float(buf, 20, outdoor_temperature);
    _mav_put_float(buf, 24, indoor_temperature);
    _mav_put_float(buf, 28, indoor_humidity);
    _mav_put_float(buf, 32, outdoor_humidity);
    _mav_put_float(buf, 36, pressure);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN);
#else
    mavlink_sky_hangar_periphery_info_t packet;
    packet.rainfall = rainfall;
    packet.wind_speed = wind_speed;
    packet.wind_direction = wind_direction;
    packet.uv_intensity = uv_intensity;
    packet.light_intensity = light_intensity;
    packet.outdoor_temperature = outdoor_temperature;
    packet.indoor_temperature = indoor_temperature;
    packet.indoor_humidity = indoor_humidity;
    packet.outdoor_humidity = outdoor_humidity;
    packet.pressure = pressure;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_MIN_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_CRC);
}

/**
 * @brief Pack a sky_hangar_periphery_info message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param rainfall  
 * @param wind_speed  
 * @param wind_direction  
 * @param uv_intensity  
 * @param light_intensity  
 * @param outdoor_temperature  
 * @param indoor_temperature  
 * @param indoor_humidity  
 * @param outdoor_humidity  
 * @param pressure  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_sky_hangar_periphery_info_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   float rainfall,float wind_speed,float wind_direction,float uv_intensity,float light_intensity,float outdoor_temperature,float indoor_temperature,float indoor_humidity,float outdoor_humidity,float pressure)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN];
    _mav_put_float(buf, 0, rainfall);
    _mav_put_float(buf, 4, wind_speed);
    _mav_put_float(buf, 8, wind_direction);
    _mav_put_float(buf, 12, uv_intensity);
    _mav_put_float(buf, 16, light_intensity);
    _mav_put_float(buf, 20, outdoor_temperature);
    _mav_put_float(buf, 24, indoor_temperature);
    _mav_put_float(buf, 28, indoor_humidity);
    _mav_put_float(buf, 32, outdoor_humidity);
    _mav_put_float(buf, 36, pressure);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN);
#else
    mavlink_sky_hangar_periphery_info_t packet;
    packet.rainfall = rainfall;
    packet.wind_speed = wind_speed;
    packet.wind_direction = wind_direction;
    packet.uv_intensity = uv_intensity;
    packet.light_intensity = light_intensity;
    packet.outdoor_temperature = outdoor_temperature;
    packet.indoor_temperature = indoor_temperature;
    packet.indoor_humidity = indoor_humidity;
    packet.outdoor_humidity = outdoor_humidity;
    packet.pressure = pressure;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_MIN_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_CRC);
}

/**
 * @brief Encode a sky_hangar_periphery_info struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param sky_hangar_periphery_info C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_sky_hangar_periphery_info_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_sky_hangar_periphery_info_t* sky_hangar_periphery_info)
{
    return mavlink_msg_sky_hangar_periphery_info_pack(system_id, component_id, msg, sky_hangar_periphery_info->rainfall, sky_hangar_periphery_info->wind_speed, sky_hangar_periphery_info->wind_direction, sky_hangar_periphery_info->uv_intensity, sky_hangar_periphery_info->light_intensity, sky_hangar_periphery_info->outdoor_temperature, sky_hangar_periphery_info->indoor_temperature, sky_hangar_periphery_info->indoor_humidity, sky_hangar_periphery_info->outdoor_humidity, sky_hangar_periphery_info->pressure);
}

/**
 * @brief Encode a sky_hangar_periphery_info struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param sky_hangar_periphery_info C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_sky_hangar_periphery_info_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_sky_hangar_periphery_info_t* sky_hangar_periphery_info)
{
    return mavlink_msg_sky_hangar_periphery_info_pack_chan(system_id, component_id, chan, msg, sky_hangar_periphery_info->rainfall, sky_hangar_periphery_info->wind_speed, sky_hangar_periphery_info->wind_direction, sky_hangar_periphery_info->uv_intensity, sky_hangar_periphery_info->light_intensity, sky_hangar_periphery_info->outdoor_temperature, sky_hangar_periphery_info->indoor_temperature, sky_hangar_periphery_info->indoor_humidity, sky_hangar_periphery_info->outdoor_humidity, sky_hangar_periphery_info->pressure);
}

/**
 * @brief Send a sky_hangar_periphery_info message
 * @param chan MAVLink channel to send the message
 *
 * @param rainfall  
 * @param wind_speed  
 * @param wind_direction  
 * @param uv_intensity  
 * @param light_intensity  
 * @param outdoor_temperature  
 * @param indoor_temperature  
 * @param indoor_humidity  
 * @param outdoor_humidity  
 * @param pressure  
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_sky_hangar_periphery_info_send(mavlink_channel_t chan, float rainfall, float wind_speed, float wind_direction, float uv_intensity, float light_intensity, float outdoor_temperature, float indoor_temperature, float indoor_humidity, float outdoor_humidity, float pressure)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN];
    _mav_put_float(buf, 0, rainfall);
    _mav_put_float(buf, 4, wind_speed);
    _mav_put_float(buf, 8, wind_direction);
    _mav_put_float(buf, 12, uv_intensity);
    _mav_put_float(buf, 16, light_intensity);
    _mav_put_float(buf, 20, outdoor_temperature);
    _mav_put_float(buf, 24, indoor_temperature);
    _mav_put_float(buf, 28, indoor_humidity);
    _mav_put_float(buf, 32, outdoor_humidity);
    _mav_put_float(buf, 36, pressure);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO, buf, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_MIN_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_CRC);
#else
    mavlink_sky_hangar_periphery_info_t packet;
    packet.rainfall = rainfall;
    packet.wind_speed = wind_speed;
    packet.wind_direction = wind_direction;
    packet.uv_intensity = uv_intensity;
    packet.light_intensity = light_intensity;
    packet.outdoor_temperature = outdoor_temperature;
    packet.indoor_temperature = indoor_temperature;
    packet.indoor_humidity = indoor_humidity;
    packet.outdoor_humidity = outdoor_humidity;
    packet.pressure = pressure;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO, (const char *)&packet, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_MIN_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_CRC);
#endif
}

/**
 * @brief Send a sky_hangar_periphery_info message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_sky_hangar_periphery_info_send_struct(mavlink_channel_t chan, const mavlink_sky_hangar_periphery_info_t* sky_hangar_periphery_info)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_sky_hangar_periphery_info_send(chan, sky_hangar_periphery_info->rainfall, sky_hangar_periphery_info->wind_speed, sky_hangar_periphery_info->wind_direction, sky_hangar_periphery_info->uv_intensity, sky_hangar_periphery_info->light_intensity, sky_hangar_periphery_info->outdoor_temperature, sky_hangar_periphery_info->indoor_temperature, sky_hangar_periphery_info->indoor_humidity, sky_hangar_periphery_info->outdoor_humidity, sky_hangar_periphery_info->pressure);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO, (const char *)sky_hangar_periphery_info, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_MIN_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_CRC);
#endif
}

#if MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_sky_hangar_periphery_info_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  float rainfall, float wind_speed, float wind_direction, float uv_intensity, float light_intensity, float outdoor_temperature, float indoor_temperature, float indoor_humidity, float outdoor_humidity, float pressure)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, rainfall);
    _mav_put_float(buf, 4, wind_speed);
    _mav_put_float(buf, 8, wind_direction);
    _mav_put_float(buf, 12, uv_intensity);
    _mav_put_float(buf, 16, light_intensity);
    _mav_put_float(buf, 20, outdoor_temperature);
    _mav_put_float(buf, 24, indoor_temperature);
    _mav_put_float(buf, 28, indoor_humidity);
    _mav_put_float(buf, 32, outdoor_humidity);
    _mav_put_float(buf, 36, pressure);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO, buf, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_MIN_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_CRC);
#else
    mavlink_sky_hangar_periphery_info_t *packet = (mavlink_sky_hangar_periphery_info_t *)msgbuf;
    packet->rainfall = rainfall;
    packet->wind_speed = wind_speed;
    packet->wind_direction = wind_direction;
    packet->uv_intensity = uv_intensity;
    packet->light_intensity = light_intensity;
    packet->outdoor_temperature = outdoor_temperature;
    packet->indoor_temperature = indoor_temperature;
    packet->indoor_humidity = indoor_humidity;
    packet->outdoor_humidity = outdoor_humidity;
    packet->pressure = pressure;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO, (const char *)packet, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_MIN_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_CRC);
#endif
}
#endif

#endif

// MESSAGE SKY_HANGAR_PERIPHERY_INFO UNPACKING


/**
 * @brief Get field rainfall from sky_hangar_periphery_info message
 *
 * @return  
 */
static inline float mavlink_msg_sky_hangar_periphery_info_get_rainfall(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Get field wind_speed from sky_hangar_periphery_info message
 *
 * @return  
 */
static inline float mavlink_msg_sky_hangar_periphery_info_get_wind_speed(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field wind_direction from sky_hangar_periphery_info message
 *
 * @return  
 */
static inline float mavlink_msg_sky_hangar_periphery_info_get_wind_direction(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field uv_intensity from sky_hangar_periphery_info message
 *
 * @return  
 */
static inline float mavlink_msg_sky_hangar_periphery_info_get_uv_intensity(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field light_intensity from sky_hangar_periphery_info message
 *
 * @return  
 */
static inline float mavlink_msg_sky_hangar_periphery_info_get_light_intensity(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field outdoor_temperature from sky_hangar_periphery_info message
 *
 * @return  
 */
static inline float mavlink_msg_sky_hangar_periphery_info_get_outdoor_temperature(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field indoor_temperature from sky_hangar_periphery_info message
 *
 * @return  
 */
static inline float mavlink_msg_sky_hangar_periphery_info_get_indoor_temperature(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  24);
}

/**
 * @brief Get field indoor_humidity from sky_hangar_periphery_info message
 *
 * @return  
 */
static inline float mavlink_msg_sky_hangar_periphery_info_get_indoor_humidity(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Get field outdoor_humidity from sky_hangar_periphery_info message
 *
 * @return  
 */
static inline float mavlink_msg_sky_hangar_periphery_info_get_outdoor_humidity(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  32);
}

/**
 * @brief Get field pressure from sky_hangar_periphery_info message
 *
 * @return  
 */
static inline float mavlink_msg_sky_hangar_periphery_info_get_pressure(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  36);
}

/**
 * @brief Decode a sky_hangar_periphery_info message into a struct
 *
 * @param msg The message to decode
 * @param sky_hangar_periphery_info C-struct to decode the message contents into
 */
static inline void mavlink_msg_sky_hangar_periphery_info_decode(const mavlink_message_t* msg, mavlink_sky_hangar_periphery_info_t* sky_hangar_periphery_info)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    sky_hangar_periphery_info->rainfall = mavlink_msg_sky_hangar_periphery_info_get_rainfall(msg);
    sky_hangar_periphery_info->wind_speed = mavlink_msg_sky_hangar_periphery_info_get_wind_speed(msg);
    sky_hangar_periphery_info->wind_direction = mavlink_msg_sky_hangar_periphery_info_get_wind_direction(msg);
    sky_hangar_periphery_info->uv_intensity = mavlink_msg_sky_hangar_periphery_info_get_uv_intensity(msg);
    sky_hangar_periphery_info->light_intensity = mavlink_msg_sky_hangar_periphery_info_get_light_intensity(msg);
    sky_hangar_periphery_info->outdoor_temperature = mavlink_msg_sky_hangar_periphery_info_get_outdoor_temperature(msg);
    sky_hangar_periphery_info->indoor_temperature = mavlink_msg_sky_hangar_periphery_info_get_indoor_temperature(msg);
    sky_hangar_periphery_info->indoor_humidity = mavlink_msg_sky_hangar_periphery_info_get_indoor_humidity(msg);
    sky_hangar_periphery_info->outdoor_humidity = mavlink_msg_sky_hangar_periphery_info_get_outdoor_humidity(msg);
    sky_hangar_periphery_info->pressure = mavlink_msg_sky_hangar_periphery_info_get_pressure(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN? msg->len : MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN;
        memset(sky_hangar_periphery_info, 0, MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_LEN);
    memcpy(sky_hangar_periphery_info, _MAV_PAYLOAD(msg), len);
#endif
}
