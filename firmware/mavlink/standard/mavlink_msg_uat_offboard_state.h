#pragma once
// MESSAGE UAT_OFFBOARD_STATE PACKING

#define MAVLINK_MSG_ID_UAT_OFFBOARD_STATE 190


typedef struct __mavlink_uat_offboard_state_t {
 int16_t cpuload; /*<  Empty */
 int8_t temperature; /*<  temperature*/
} mavlink_uat_offboard_state_t;

#define MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN 3
#define MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_MIN_LEN 3
#define MAVLINK_MSG_ID_190_LEN 3
#define MAVLINK_MSG_ID_190_MIN_LEN 3

#define MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_CRC 111
#define MAVLINK_MSG_ID_190_CRC 111



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_OFFBOARD_STATE { \
    190, \
    "UAT_OFFBOARD_STATE", \
    2, \
    {  { "temperature", NULL, MAVLINK_TYPE_INT8_T, 0, 2, offsetof(mavlink_uat_offboard_state_t, temperature) }, \
         { "cpuload", NULL, MAVLINK_TYPE_INT16_T, 0, 0, offsetof(mavlink_uat_offboard_state_t, cpuload) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_OFFBOARD_STATE { \
    "UAT_OFFBOARD_STATE", \
    2, \
    {  { "temperature", NULL, MAVLINK_TYPE_INT8_T, 0, 2, offsetof(mavlink_uat_offboard_state_t, temperature) }, \
         { "cpuload", NULL, MAVLINK_TYPE_INT16_T, 0, 0, offsetof(mavlink_uat_offboard_state_t, cpuload) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_offboard_state message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param temperature  temperature
 * @param cpuload  Empty 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_offboard_state_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               int8_t temperature, int16_t cpuload)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN];
    _mav_put_int16_t(buf, 0, cpuload);
    _mav_put_int8_t(buf, 2, temperature);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN);
#else
    mavlink_uat_offboard_state_t packet;
    packet.cpuload = cpuload;
    packet.temperature = temperature;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_OFFBOARD_STATE;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_MIN_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_CRC);
}

/**
 * @brief Pack a uat_offboard_state message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param temperature  temperature
 * @param cpuload  Empty 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_offboard_state_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   int8_t temperature,int16_t cpuload)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN];
    _mav_put_int16_t(buf, 0, cpuload);
    _mav_put_int8_t(buf, 2, temperature);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN);
#else
    mavlink_uat_offboard_state_t packet;
    packet.cpuload = cpuload;
    packet.temperature = temperature;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_OFFBOARD_STATE;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_MIN_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_CRC);
}

/**
 * @brief Encode a uat_offboard_state struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_offboard_state C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_offboard_state_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_offboard_state_t* uat_offboard_state)
{
    return mavlink_msg_uat_offboard_state_pack(system_id, component_id, msg, uat_offboard_state->temperature, uat_offboard_state->cpuload);
}

/**
 * @brief Encode a uat_offboard_state struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_offboard_state C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_offboard_state_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_offboard_state_t* uat_offboard_state)
{
    return mavlink_msg_uat_offboard_state_pack_chan(system_id, component_id, chan, msg, uat_offboard_state->temperature, uat_offboard_state->cpuload);
}

/**
 * @brief Send a uat_offboard_state message
 * @param chan MAVLink channel to send the message
 *
 * @param temperature  temperature
 * @param cpuload  Empty 
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_offboard_state_send(mavlink_channel_t chan, int8_t temperature, int16_t cpuload)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN];
    _mav_put_int16_t(buf, 0, cpuload);
    _mav_put_int8_t(buf, 2, temperature);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE, buf, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_MIN_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_CRC);
#else
    mavlink_uat_offboard_state_t packet;
    packet.cpuload = cpuload;
    packet.temperature = temperature;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE, (const char *)&packet, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_MIN_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_CRC);
#endif
}

/**
 * @brief Send a uat_offboard_state message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_offboard_state_send_struct(mavlink_channel_t chan, const mavlink_uat_offboard_state_t* uat_offboard_state)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_offboard_state_send(chan, uat_offboard_state->temperature, uat_offboard_state->cpuload);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE, (const char *)uat_offboard_state, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_MIN_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_offboard_state_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  int8_t temperature, int16_t cpuload)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_int16_t(buf, 0, cpuload);
    _mav_put_int8_t(buf, 2, temperature);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE, buf, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_MIN_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_CRC);
#else
    mavlink_uat_offboard_state_t *packet = (mavlink_uat_offboard_state_t *)msgbuf;
    packet->cpuload = cpuload;
    packet->temperature = temperature;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE, (const char *)packet, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_MIN_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_OFFBOARD_STATE UNPACKING


/**
 * @brief Get field temperature from uat_offboard_state message
 *
 * @return  temperature
 */
static inline int8_t mavlink_msg_uat_offboard_state_get_temperature(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int8_t(msg,  2);
}

/**
 * @brief Get field cpuload from uat_offboard_state message
 *
 * @return  Empty 
 */
static inline int16_t mavlink_msg_uat_offboard_state_get_cpuload(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  0);
}

/**
 * @brief Decode a uat_offboard_state message into a struct
 *
 * @param msg The message to decode
 * @param uat_offboard_state C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_offboard_state_decode(const mavlink_message_t* msg, mavlink_uat_offboard_state_t* uat_offboard_state)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_offboard_state->cpuload = mavlink_msg_uat_offboard_state_get_cpuload(msg);
    uat_offboard_state->temperature = mavlink_msg_uat_offboard_state_get_temperature(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN? msg->len : MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN;
        memset(uat_offboard_state, 0, MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_LEN);
    memcpy(uat_offboard_state, _MAV_PAYLOAD(msg), len);
#endif
}
