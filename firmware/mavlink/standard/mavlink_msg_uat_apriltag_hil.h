#pragma once
// MESSAGE UAT_APRILTAG_HIL PACKING

#define MAVLINK_MSG_ID_UAT_APRILTAG_HIL 889


typedef struct __mavlink_uat_apriltag_hil_t {
 float position_x; /*<  */
 float position_y; /*<  */
 float position_z; /*<  */
 float roll; /*<  */
 float pitch; /*<  */
 float yaw; /*<  */
} mavlink_uat_apriltag_hil_t;

#define MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN 24
#define MAVLINK_MSG_ID_UAT_APRILTAG_HIL_MIN_LEN 24
#define MAVLINK_MSG_ID_889_LEN 24
#define MAVLINK_MSG_ID_889_MIN_LEN 24

#define MAVLINK_MSG_ID_UAT_APRILTAG_HIL_CRC 62
#define MAVLINK_MSG_ID_889_CRC 62



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_APRILTAG_HIL { \
    889, \
    "UAT_APRILTAG_HIL", \
    6, \
    {  { "position_x", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_uat_apriltag_hil_t, position_x) }, \
         { "position_y", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_uat_apriltag_hil_t, position_y) }, \
         { "position_z", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_uat_apriltag_hil_t, position_z) }, \
         { "roll", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_uat_apriltag_hil_t, roll) }, \
         { "pitch", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_uat_apriltag_hil_t, pitch) }, \
         { "yaw", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_uat_apriltag_hil_t, yaw) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_APRILTAG_HIL { \
    "UAT_APRILTAG_HIL", \
    6, \
    {  { "position_x", NULL, MAVLINK_TYPE_FLOAT, 0, 0, offsetof(mavlink_uat_apriltag_hil_t, position_x) }, \
         { "position_y", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_uat_apriltag_hil_t, position_y) }, \
         { "position_z", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_uat_apriltag_hil_t, position_z) }, \
         { "roll", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_uat_apriltag_hil_t, roll) }, \
         { "pitch", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_uat_apriltag_hil_t, pitch) }, \
         { "yaw", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_uat_apriltag_hil_t, yaw) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_apriltag_hil message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param position_x  
 * @param position_y  
 * @param position_z  
 * @param roll  
 * @param pitch  
 * @param yaw  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_apriltag_hil_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               float position_x, float position_y, float position_z, float roll, float pitch, float yaw)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN];
    _mav_put_float(buf, 0, position_x);
    _mav_put_float(buf, 4, position_y);
    _mav_put_float(buf, 8, position_z);
    _mav_put_float(buf, 12, roll);
    _mav_put_float(buf, 16, pitch);
    _mav_put_float(buf, 20, yaw);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN);
#else
    mavlink_uat_apriltag_hil_t packet;
    packet.position_x = position_x;
    packet.position_y = position_y;
    packet.position_z = position_z;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_APRILTAG_HIL;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_CRC);
}

/**
 * @brief Pack a uat_apriltag_hil message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param position_x  
 * @param position_y  
 * @param position_z  
 * @param roll  
 * @param pitch  
 * @param yaw  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_apriltag_hil_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   float position_x,float position_y,float position_z,float roll,float pitch,float yaw)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN];
    _mav_put_float(buf, 0, position_x);
    _mav_put_float(buf, 4, position_y);
    _mav_put_float(buf, 8, position_z);
    _mav_put_float(buf, 12, roll);
    _mav_put_float(buf, 16, pitch);
    _mav_put_float(buf, 20, yaw);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN);
#else
    mavlink_uat_apriltag_hil_t packet;
    packet.position_x = position_x;
    packet.position_y = position_y;
    packet.position_z = position_z;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_APRILTAG_HIL;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_CRC);
}

/**
 * @brief Encode a uat_apriltag_hil struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_apriltag_hil C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_apriltag_hil_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_apriltag_hil_t* uat_apriltag_hil)
{
    return mavlink_msg_uat_apriltag_hil_pack(system_id, component_id, msg, uat_apriltag_hil->position_x, uat_apriltag_hil->position_y, uat_apriltag_hil->position_z, uat_apriltag_hil->roll, uat_apriltag_hil->pitch, uat_apriltag_hil->yaw);
}

/**
 * @brief Encode a uat_apriltag_hil struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_apriltag_hil C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_apriltag_hil_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_apriltag_hil_t* uat_apriltag_hil)
{
    return mavlink_msg_uat_apriltag_hil_pack_chan(system_id, component_id, chan, msg, uat_apriltag_hil->position_x, uat_apriltag_hil->position_y, uat_apriltag_hil->position_z, uat_apriltag_hil->roll, uat_apriltag_hil->pitch, uat_apriltag_hil->yaw);
}

/**
 * @brief Send a uat_apriltag_hil message
 * @param chan MAVLink channel to send the message
 *
 * @param position_x  
 * @param position_y  
 * @param position_z  
 * @param roll  
 * @param pitch  
 * @param yaw  
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_apriltag_hil_send(mavlink_channel_t chan, float position_x, float position_y, float position_z, float roll, float pitch, float yaw)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN];
    _mav_put_float(buf, 0, position_x);
    _mav_put_float(buf, 4, position_y);
    _mav_put_float(buf, 8, position_z);
    _mav_put_float(buf, 12, roll);
    _mav_put_float(buf, 16, pitch);
    _mav_put_float(buf, 20, yaw);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_APRILTAG_HIL, buf, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_CRC);
#else
    mavlink_uat_apriltag_hil_t packet;
    packet.position_x = position_x;
    packet.position_y = position_y;
    packet.position_z = position_z;
    packet.roll = roll;
    packet.pitch = pitch;
    packet.yaw = yaw;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_APRILTAG_HIL, (const char *)&packet, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_CRC);
#endif
}

/**
 * @brief Send a uat_apriltag_hil message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_apriltag_hil_send_struct(mavlink_channel_t chan, const mavlink_uat_apriltag_hil_t* uat_apriltag_hil)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_apriltag_hil_send(chan, uat_apriltag_hil->position_x, uat_apriltag_hil->position_y, uat_apriltag_hil->position_z, uat_apriltag_hil->roll, uat_apriltag_hil->pitch, uat_apriltag_hil->yaw);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_APRILTAG_HIL, (const char *)uat_apriltag_hil, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_apriltag_hil_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  float position_x, float position_y, float position_z, float roll, float pitch, float yaw)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_float(buf, 0, position_x);
    _mav_put_float(buf, 4, position_y);
    _mav_put_float(buf, 8, position_z);
    _mav_put_float(buf, 12, roll);
    _mav_put_float(buf, 16, pitch);
    _mav_put_float(buf, 20, yaw);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_APRILTAG_HIL, buf, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_CRC);
#else
    mavlink_uat_apriltag_hil_t *packet = (mavlink_uat_apriltag_hil_t *)msgbuf;
    packet->position_x = position_x;
    packet->position_y = position_y;
    packet->position_z = position_z;
    packet->roll = roll;
    packet->pitch = pitch;
    packet->yaw = yaw;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_APRILTAG_HIL, (const char *)packet, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_APRILTAG_HIL UNPACKING


/**
 * @brief Get field position_x from uat_apriltag_hil message
 *
 * @return  
 */
static inline float mavlink_msg_uat_apriltag_hil_get_position_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  0);
}

/**
 * @brief Get field position_y from uat_apriltag_hil message
 *
 * @return  
 */
static inline float mavlink_msg_uat_apriltag_hil_get_position_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field position_z from uat_apriltag_hil message
 *
 * @return  
 */
static inline float mavlink_msg_uat_apriltag_hil_get_position_z(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field roll from uat_apriltag_hil message
 *
 * @return  
 */
static inline float mavlink_msg_uat_apriltag_hil_get_roll(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field pitch from uat_apriltag_hil message
 *
 * @return  
 */
static inline float mavlink_msg_uat_apriltag_hil_get_pitch(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field yaw from uat_apriltag_hil message
 *
 * @return  
 */
static inline float mavlink_msg_uat_apriltag_hil_get_yaw(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Decode a uat_apriltag_hil message into a struct
 *
 * @param msg The message to decode
 * @param uat_apriltag_hil C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_apriltag_hil_decode(const mavlink_message_t* msg, mavlink_uat_apriltag_hil_t* uat_apriltag_hil)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_apriltag_hil->position_x = mavlink_msg_uat_apriltag_hil_get_position_x(msg);
    uat_apriltag_hil->position_y = mavlink_msg_uat_apriltag_hil_get_position_y(msg);
    uat_apriltag_hil->position_z = mavlink_msg_uat_apriltag_hil_get_position_z(msg);
    uat_apriltag_hil->roll = mavlink_msg_uat_apriltag_hil_get_roll(msg);
    uat_apriltag_hil->pitch = mavlink_msg_uat_apriltag_hil_get_pitch(msg);
    uat_apriltag_hil->yaw = mavlink_msg_uat_apriltag_hil_get_yaw(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN? msg->len : MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN;
        memset(uat_apriltag_hil, 0, MAVLINK_MSG_ID_UAT_APRILTAG_HIL_LEN);
    memcpy(uat_apriltag_hil, _MAV_PAYLOAD(msg), len);
#endif
}
