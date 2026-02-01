#pragma once
// MESSAGE UAT_BATTERY_STATUS PACKING

#define MAVLINK_MSG_ID_UAT_BATTERY_STATUS 196


typedef struct __mavlink_uat_battery_status_t {
 uint32_t device_id; /*<  Battery ID*/
 uint32_t time_remaining; /*< [s] Remaining battery time*/
 uint16_t state; /*<   bitmask of battery state*/
 uint16_t voltage_battery; /*< [mV] Battery voltage*/
 int16_t current_battery; /*< [mA] Battery current*/
 uint16_t cycle_count; /*<  Charge/discharge cycle count. UINT16_MAX: field not provided.*/
 uint16_t voltages[14]; /*< [mV] Battery voltage of cells 1 to 14*/
 uint8_t health; /*< [%]  */
 int8_t battery_remaining; /*< [%] Battery energy remaining*/
 int8_t temperature; /*< [cdegC] Battery energy remaining*/
} mavlink_uat_battery_status_t;

#define MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN 47
#define MAVLINK_MSG_ID_UAT_BATTERY_STATUS_MIN_LEN 47
#define MAVLINK_MSG_ID_196_LEN 47
#define MAVLINK_MSG_ID_196_MIN_LEN 47

#define MAVLINK_MSG_ID_UAT_BATTERY_STATUS_CRC 130
#define MAVLINK_MSG_ID_196_CRC 130

#define MAVLINK_MSG_UAT_BATTERY_STATUS_FIELD_VOLTAGES_LEN 14

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_BATTERY_STATUS { \
    196, \
    "UAT_BATTERY_STATUS", \
    10, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_battery_status_t, device_id) }, \
         { "state", NULL, MAVLINK_TYPE_UINT16_T, 0, 8, offsetof(mavlink_uat_battery_status_t, state) }, \
         { "health", NULL, MAVLINK_TYPE_UINT8_T, 0, 44, offsetof(mavlink_uat_battery_status_t, health) }, \
         { "voltage_battery", NULL, MAVLINK_TYPE_UINT16_T, 0, 10, offsetof(mavlink_uat_battery_status_t, voltage_battery) }, \
         { "current_battery", NULL, MAVLINK_TYPE_INT16_T, 0, 12, offsetof(mavlink_uat_battery_status_t, current_battery) }, \
         { "battery_remaining", NULL, MAVLINK_TYPE_INT8_T, 0, 45, offsetof(mavlink_uat_battery_status_t, battery_remaining) }, \
         { "time_remaining", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_uat_battery_status_t, time_remaining) }, \
         { "temperature", NULL, MAVLINK_TYPE_INT8_T, 0, 46, offsetof(mavlink_uat_battery_status_t, temperature) }, \
         { "cycle_count", NULL, MAVLINK_TYPE_UINT16_T, 0, 14, offsetof(mavlink_uat_battery_status_t, cycle_count) }, \
         { "voltages", NULL, MAVLINK_TYPE_UINT16_T, 14, 16, offsetof(mavlink_uat_battery_status_t, voltages) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_BATTERY_STATUS { \
    "UAT_BATTERY_STATUS", \
    10, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_battery_status_t, device_id) }, \
         { "state", NULL, MAVLINK_TYPE_UINT16_T, 0, 8, offsetof(mavlink_uat_battery_status_t, state) }, \
         { "health", NULL, MAVLINK_TYPE_UINT8_T, 0, 44, offsetof(mavlink_uat_battery_status_t, health) }, \
         { "voltage_battery", NULL, MAVLINK_TYPE_UINT16_T, 0, 10, offsetof(mavlink_uat_battery_status_t, voltage_battery) }, \
         { "current_battery", NULL, MAVLINK_TYPE_INT16_T, 0, 12, offsetof(mavlink_uat_battery_status_t, current_battery) }, \
         { "battery_remaining", NULL, MAVLINK_TYPE_INT8_T, 0, 45, offsetof(mavlink_uat_battery_status_t, battery_remaining) }, \
         { "time_remaining", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_uat_battery_status_t, time_remaining) }, \
         { "temperature", NULL, MAVLINK_TYPE_INT8_T, 0, 46, offsetof(mavlink_uat_battery_status_t, temperature) }, \
         { "cycle_count", NULL, MAVLINK_TYPE_UINT16_T, 0, 14, offsetof(mavlink_uat_battery_status_t, cycle_count) }, \
         { "voltages", NULL, MAVLINK_TYPE_UINT16_T, 14, 16, offsetof(mavlink_uat_battery_status_t, voltages) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_battery_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param device_id  Battery ID
 * @param state   bitmask of battery state
 * @param health [%]  
 * @param voltage_battery [mV] Battery voltage
 * @param current_battery [mA] Battery current
 * @param battery_remaining [%] Battery energy remaining
 * @param time_remaining [s] Remaining battery time
 * @param temperature [cdegC] Battery energy remaining
 * @param cycle_count  Charge/discharge cycle count. UINT16_MAX: field not provided.
 * @param voltages [mV] Battery voltage of cells 1 to 14
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_battery_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t device_id, uint16_t state, uint8_t health, uint16_t voltage_battery, int16_t current_battery, int8_t battery_remaining, uint32_t time_remaining, int8_t temperature, uint16_t cycle_count, const uint16_t *voltages)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_uint32_t(buf, 4, time_remaining);
    _mav_put_uint16_t(buf, 8, state);
    _mav_put_uint16_t(buf, 10, voltage_battery);
    _mav_put_int16_t(buf, 12, current_battery);
    _mav_put_uint16_t(buf, 14, cycle_count);
    _mav_put_uint8_t(buf, 44, health);
    _mav_put_int8_t(buf, 45, battery_remaining);
    _mav_put_int8_t(buf, 46, temperature);
    _mav_put_uint16_t_array(buf, 16, voltages, 14);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN);
#else
    mavlink_uat_battery_status_t packet;
    packet.device_id = device_id;
    packet.time_remaining = time_remaining;
    packet.state = state;
    packet.voltage_battery = voltage_battery;
    packet.current_battery = current_battery;
    packet.cycle_count = cycle_count;
    packet.health = health;
    packet.battery_remaining = battery_remaining;
    packet.temperature = temperature;
    mav_array_memcpy(packet.voltages, voltages, sizeof(uint16_t)*14);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_BATTERY_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_CRC);
}

/**
 * @brief Pack a uat_battery_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param device_id  Battery ID
 * @param state   bitmask of battery state
 * @param health [%]  
 * @param voltage_battery [mV] Battery voltage
 * @param current_battery [mA] Battery current
 * @param battery_remaining [%] Battery energy remaining
 * @param time_remaining [s] Remaining battery time
 * @param temperature [cdegC] Battery energy remaining
 * @param cycle_count  Charge/discharge cycle count. UINT16_MAX: field not provided.
 * @param voltages [mV] Battery voltage of cells 1 to 14
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_battery_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t device_id,uint16_t state,uint8_t health,uint16_t voltage_battery,int16_t current_battery,int8_t battery_remaining,uint32_t time_remaining,int8_t temperature,uint16_t cycle_count,const uint16_t *voltages)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_uint32_t(buf, 4, time_remaining);
    _mav_put_uint16_t(buf, 8, state);
    _mav_put_uint16_t(buf, 10, voltage_battery);
    _mav_put_int16_t(buf, 12, current_battery);
    _mav_put_uint16_t(buf, 14, cycle_count);
    _mav_put_uint8_t(buf, 44, health);
    _mav_put_int8_t(buf, 45, battery_remaining);
    _mav_put_int8_t(buf, 46, temperature);
    _mav_put_uint16_t_array(buf, 16, voltages, 14);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN);
#else
    mavlink_uat_battery_status_t packet;
    packet.device_id = device_id;
    packet.time_remaining = time_remaining;
    packet.state = state;
    packet.voltage_battery = voltage_battery;
    packet.current_battery = current_battery;
    packet.cycle_count = cycle_count;
    packet.health = health;
    packet.battery_remaining = battery_remaining;
    packet.temperature = temperature;
    mav_array_memcpy(packet.voltages, voltages, sizeof(uint16_t)*14);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_BATTERY_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_CRC);
}

/**
 * @brief Encode a uat_battery_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_battery_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_battery_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_battery_status_t* uat_battery_status)
{
    return mavlink_msg_uat_battery_status_pack(system_id, component_id, msg, uat_battery_status->device_id, uat_battery_status->state, uat_battery_status->health, uat_battery_status->voltage_battery, uat_battery_status->current_battery, uat_battery_status->battery_remaining, uat_battery_status->time_remaining, uat_battery_status->temperature, uat_battery_status->cycle_count, uat_battery_status->voltages);
}

/**
 * @brief Encode a uat_battery_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_battery_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_battery_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_battery_status_t* uat_battery_status)
{
    return mavlink_msg_uat_battery_status_pack_chan(system_id, component_id, chan, msg, uat_battery_status->device_id, uat_battery_status->state, uat_battery_status->health, uat_battery_status->voltage_battery, uat_battery_status->current_battery, uat_battery_status->battery_remaining, uat_battery_status->time_remaining, uat_battery_status->temperature, uat_battery_status->cycle_count, uat_battery_status->voltages);
}

/**
 * @brief Send a uat_battery_status message
 * @param chan MAVLink channel to send the message
 *
 * @param device_id  Battery ID
 * @param state   bitmask of battery state
 * @param health [%]  
 * @param voltage_battery [mV] Battery voltage
 * @param current_battery [mA] Battery current
 * @param battery_remaining [%] Battery energy remaining
 * @param time_remaining [s] Remaining battery time
 * @param temperature [cdegC] Battery energy remaining
 * @param cycle_count  Charge/discharge cycle count. UINT16_MAX: field not provided.
 * @param voltages [mV] Battery voltage of cells 1 to 14
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_battery_status_send(mavlink_channel_t chan, uint32_t device_id, uint16_t state, uint8_t health, uint16_t voltage_battery, int16_t current_battery, int8_t battery_remaining, uint32_t time_remaining, int8_t temperature, uint16_t cycle_count, const uint16_t *voltages)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_uint32_t(buf, 4, time_remaining);
    _mav_put_uint16_t(buf, 8, state);
    _mav_put_uint16_t(buf, 10, voltage_battery);
    _mav_put_int16_t(buf, 12, current_battery);
    _mav_put_uint16_t(buf, 14, cycle_count);
    _mav_put_uint8_t(buf, 44, health);
    _mav_put_int8_t(buf, 45, battery_remaining);
    _mav_put_int8_t(buf, 46, temperature);
    _mav_put_uint16_t_array(buf, 16, voltages, 14);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_BATTERY_STATUS, buf, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_CRC);
#else
    mavlink_uat_battery_status_t packet;
    packet.device_id = device_id;
    packet.time_remaining = time_remaining;
    packet.state = state;
    packet.voltage_battery = voltage_battery;
    packet.current_battery = current_battery;
    packet.cycle_count = cycle_count;
    packet.health = health;
    packet.battery_remaining = battery_remaining;
    packet.temperature = temperature;
    mav_array_memcpy(packet.voltages, voltages, sizeof(uint16_t)*14);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_BATTERY_STATUS, (const char *)&packet, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_CRC);
#endif
}

/**
 * @brief Send a uat_battery_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_battery_status_send_struct(mavlink_channel_t chan, const mavlink_uat_battery_status_t* uat_battery_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_battery_status_send(chan, uat_battery_status->device_id, uat_battery_status->state, uat_battery_status->health, uat_battery_status->voltage_battery, uat_battery_status->current_battery, uat_battery_status->battery_remaining, uat_battery_status->time_remaining, uat_battery_status->temperature, uat_battery_status->cycle_count, uat_battery_status->voltages);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_BATTERY_STATUS, (const char *)uat_battery_status, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_battery_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t device_id, uint16_t state, uint8_t health, uint16_t voltage_battery, int16_t current_battery, int8_t battery_remaining, uint32_t time_remaining, int8_t temperature, uint16_t cycle_count, const uint16_t *voltages)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_uint32_t(buf, 4, time_remaining);
    _mav_put_uint16_t(buf, 8, state);
    _mav_put_uint16_t(buf, 10, voltage_battery);
    _mav_put_int16_t(buf, 12, current_battery);
    _mav_put_uint16_t(buf, 14, cycle_count);
    _mav_put_uint8_t(buf, 44, health);
    _mav_put_int8_t(buf, 45, battery_remaining);
    _mav_put_int8_t(buf, 46, temperature);
    _mav_put_uint16_t_array(buf, 16, voltages, 14);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_BATTERY_STATUS, buf, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_CRC);
#else
    mavlink_uat_battery_status_t *packet = (mavlink_uat_battery_status_t *)msgbuf;
    packet->device_id = device_id;
    packet->time_remaining = time_remaining;
    packet->state = state;
    packet->voltage_battery = voltage_battery;
    packet->current_battery = current_battery;
    packet->cycle_count = cycle_count;
    packet->health = health;
    packet->battery_remaining = battery_remaining;
    packet->temperature = temperature;
    mav_array_memcpy(packet->voltages, voltages, sizeof(uint16_t)*14);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_BATTERY_STATUS, (const char *)packet, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_BATTERY_STATUS UNPACKING


/**
 * @brief Get field device_id from uat_battery_status message
 *
 * @return  Battery ID
 */
static inline uint32_t mavlink_msg_uat_battery_status_get_device_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field state from uat_battery_status message
 *
 * @return   bitmask of battery state
 */
static inline uint16_t mavlink_msg_uat_battery_status_get_state(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  8);
}

/**
 * @brief Get field health from uat_battery_status message
 *
 * @return [%]  
 */
static inline uint8_t mavlink_msg_uat_battery_status_get_health(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  44);
}

/**
 * @brief Get field voltage_battery from uat_battery_status message
 *
 * @return [mV] Battery voltage
 */
static inline uint16_t mavlink_msg_uat_battery_status_get_voltage_battery(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  10);
}

/**
 * @brief Get field current_battery from uat_battery_status message
 *
 * @return [mA] Battery current
 */
static inline int16_t mavlink_msg_uat_battery_status_get_current_battery(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  12);
}

/**
 * @brief Get field battery_remaining from uat_battery_status message
 *
 * @return [%] Battery energy remaining
 */
static inline int8_t mavlink_msg_uat_battery_status_get_battery_remaining(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int8_t(msg,  45);
}

/**
 * @brief Get field time_remaining from uat_battery_status message
 *
 * @return [s] Remaining battery time
 */
static inline uint32_t mavlink_msg_uat_battery_status_get_time_remaining(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  4);
}

/**
 * @brief Get field temperature from uat_battery_status message
 *
 * @return [cdegC] Battery energy remaining
 */
static inline int8_t mavlink_msg_uat_battery_status_get_temperature(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int8_t(msg,  46);
}

/**
 * @brief Get field cycle_count from uat_battery_status message
 *
 * @return  Charge/discharge cycle count. UINT16_MAX: field not provided.
 */
static inline uint16_t mavlink_msg_uat_battery_status_get_cycle_count(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  14);
}

/**
 * @brief Get field voltages from uat_battery_status message
 *
 * @return [mV] Battery voltage of cells 1 to 14
 */
static inline uint16_t mavlink_msg_uat_battery_status_get_voltages(const mavlink_message_t* msg, uint16_t *voltages)
{
    return _MAV_RETURN_uint16_t_array(msg, voltages, 14,  16);
}

/**
 * @brief Decode a uat_battery_status message into a struct
 *
 * @param msg The message to decode
 * @param uat_battery_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_battery_status_decode(const mavlink_message_t* msg, mavlink_uat_battery_status_t* uat_battery_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_battery_status->device_id = mavlink_msg_uat_battery_status_get_device_id(msg);
    uat_battery_status->time_remaining = mavlink_msg_uat_battery_status_get_time_remaining(msg);
    uat_battery_status->state = mavlink_msg_uat_battery_status_get_state(msg);
    uat_battery_status->voltage_battery = mavlink_msg_uat_battery_status_get_voltage_battery(msg);
    uat_battery_status->current_battery = mavlink_msg_uat_battery_status_get_current_battery(msg);
    uat_battery_status->cycle_count = mavlink_msg_uat_battery_status_get_cycle_count(msg);
    mavlink_msg_uat_battery_status_get_voltages(msg, uat_battery_status->voltages);
    uat_battery_status->health = mavlink_msg_uat_battery_status_get_health(msg);
    uat_battery_status->battery_remaining = mavlink_msg_uat_battery_status_get_battery_remaining(msg);
    uat_battery_status->temperature = mavlink_msg_uat_battery_status_get_temperature(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN? msg->len : MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN;
        memset(uat_battery_status, 0, MAVLINK_MSG_ID_UAT_BATTERY_STATUS_LEN);
    memcpy(uat_battery_status, _MAV_PAYLOAD(msg), len);
#endif
}
