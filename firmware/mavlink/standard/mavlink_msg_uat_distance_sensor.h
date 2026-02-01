#pragma once
// MESSAGE UAT_DISTANCE_SENSOR PACKING

#define MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR 187


typedef struct __mavlink_uat_distance_sensor_t {
 uint16_t dis_hor[8]; /*<  Positive direction of x-axis is sector[0],each sector is 45 deg*/
 uint16_t dis_ver[2]; /*<   down direction is sector[0] */
 uint8_t bitmask_hor; /*<  bitmask[7:0] valid is true*/
 uint8_t bitmask_ver; /*<   bitmask[1:0] valid is true  */
} mavlink_uat_distance_sensor_t;

#define MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN 22
#define MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_MIN_LEN 22
#define MAVLINK_MSG_ID_187_LEN 22
#define MAVLINK_MSG_ID_187_MIN_LEN 22

#define MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_CRC 200
#define MAVLINK_MSG_ID_187_CRC 200

#define MAVLINK_MSG_UAT_DISTANCE_SENSOR_FIELD_DIS_HOR_LEN 8
#define MAVLINK_MSG_UAT_DISTANCE_SENSOR_FIELD_DIS_VER_LEN 2

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_DISTANCE_SENSOR { \
    187, \
    "UAT_DISTANCE_SENSOR", \
    4, \
    {  { "bitmask_hor", NULL, MAVLINK_TYPE_UINT8_T, 0, 20, offsetof(mavlink_uat_distance_sensor_t, bitmask_hor) }, \
         { "dis_hor", NULL, MAVLINK_TYPE_UINT16_T, 8, 0, offsetof(mavlink_uat_distance_sensor_t, dis_hor) }, \
         { "bitmask_ver", NULL, MAVLINK_TYPE_UINT8_T, 0, 21, offsetof(mavlink_uat_distance_sensor_t, bitmask_ver) }, \
         { "dis_ver", NULL, MAVLINK_TYPE_UINT16_T, 2, 16, offsetof(mavlink_uat_distance_sensor_t, dis_ver) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_DISTANCE_SENSOR { \
    "UAT_DISTANCE_SENSOR", \
    4, \
    {  { "bitmask_hor", NULL, MAVLINK_TYPE_UINT8_T, 0, 20, offsetof(mavlink_uat_distance_sensor_t, bitmask_hor) }, \
         { "dis_hor", NULL, MAVLINK_TYPE_UINT16_T, 8, 0, offsetof(mavlink_uat_distance_sensor_t, dis_hor) }, \
         { "bitmask_ver", NULL, MAVLINK_TYPE_UINT8_T, 0, 21, offsetof(mavlink_uat_distance_sensor_t, bitmask_ver) }, \
         { "dis_ver", NULL, MAVLINK_TYPE_UINT16_T, 2, 16, offsetof(mavlink_uat_distance_sensor_t, dis_ver) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_distance_sensor message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param bitmask_hor  bitmask[7:0] valid is true
 * @param dis_hor  Positive direction of x-axis is sector[0],each sector is 45 deg
 * @param bitmask_ver   bitmask[1:0] valid is true  
 * @param dis_ver   down direction is sector[0] 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_distance_sensor_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t bitmask_hor, const uint16_t *dis_hor, uint8_t bitmask_ver, const uint16_t *dis_ver)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN];
    _mav_put_uint8_t(buf, 20, bitmask_hor);
    _mav_put_uint8_t(buf, 21, bitmask_ver);
    _mav_put_uint16_t_array(buf, 0, dis_hor, 8);
    _mav_put_uint16_t_array(buf, 16, dis_ver, 2);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN);
#else
    mavlink_uat_distance_sensor_t packet;
    packet.bitmask_hor = bitmask_hor;
    packet.bitmask_ver = bitmask_ver;
    mav_array_memcpy(packet.dis_hor, dis_hor, sizeof(uint16_t)*8);
    mav_array_memcpy(packet.dis_ver, dis_ver, sizeof(uint16_t)*2);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_CRC);
}

/**
 * @brief Pack a uat_distance_sensor message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param bitmask_hor  bitmask[7:0] valid is true
 * @param dis_hor  Positive direction of x-axis is sector[0],each sector is 45 deg
 * @param bitmask_ver   bitmask[1:0] valid is true  
 * @param dis_ver   down direction is sector[0] 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_distance_sensor_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t bitmask_hor,const uint16_t *dis_hor,uint8_t bitmask_ver,const uint16_t *dis_ver)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN];
    _mav_put_uint8_t(buf, 20, bitmask_hor);
    _mav_put_uint8_t(buf, 21, bitmask_ver);
    _mav_put_uint16_t_array(buf, 0, dis_hor, 8);
    _mav_put_uint16_t_array(buf, 16, dis_ver, 2);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN);
#else
    mavlink_uat_distance_sensor_t packet;
    packet.bitmask_hor = bitmask_hor;
    packet.bitmask_ver = bitmask_ver;
    mav_array_memcpy(packet.dis_hor, dis_hor, sizeof(uint16_t)*8);
    mav_array_memcpy(packet.dis_ver, dis_ver, sizeof(uint16_t)*2);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_CRC);
}

/**
 * @brief Encode a uat_distance_sensor struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_distance_sensor C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_distance_sensor_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_distance_sensor_t* uat_distance_sensor)
{
    return mavlink_msg_uat_distance_sensor_pack(system_id, component_id, msg, uat_distance_sensor->bitmask_hor, uat_distance_sensor->dis_hor, uat_distance_sensor->bitmask_ver, uat_distance_sensor->dis_ver);
}

/**
 * @brief Encode a uat_distance_sensor struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_distance_sensor C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_distance_sensor_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_distance_sensor_t* uat_distance_sensor)
{
    return mavlink_msg_uat_distance_sensor_pack_chan(system_id, component_id, chan, msg, uat_distance_sensor->bitmask_hor, uat_distance_sensor->dis_hor, uat_distance_sensor->bitmask_ver, uat_distance_sensor->dis_ver);
}

/**
 * @brief Send a uat_distance_sensor message
 * @param chan MAVLink channel to send the message
 *
 * @param bitmask_hor  bitmask[7:0] valid is true
 * @param dis_hor  Positive direction of x-axis is sector[0],each sector is 45 deg
 * @param bitmask_ver   bitmask[1:0] valid is true  
 * @param dis_ver   down direction is sector[0] 
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_distance_sensor_send(mavlink_channel_t chan, uint8_t bitmask_hor, const uint16_t *dis_hor, uint8_t bitmask_ver, const uint16_t *dis_ver)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN];
    _mav_put_uint8_t(buf, 20, bitmask_hor);
    _mav_put_uint8_t(buf, 21, bitmask_ver);
    _mav_put_uint16_t_array(buf, 0, dis_hor, 8);
    _mav_put_uint16_t_array(buf, 16, dis_ver, 2);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR, buf, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_CRC);
#else
    mavlink_uat_distance_sensor_t packet;
    packet.bitmask_hor = bitmask_hor;
    packet.bitmask_ver = bitmask_ver;
    mav_array_memcpy(packet.dis_hor, dis_hor, sizeof(uint16_t)*8);
    mav_array_memcpy(packet.dis_ver, dis_ver, sizeof(uint16_t)*2);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR, (const char *)&packet, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_CRC);
#endif
}

/**
 * @brief Send a uat_distance_sensor message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_distance_sensor_send_struct(mavlink_channel_t chan, const mavlink_uat_distance_sensor_t* uat_distance_sensor)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_distance_sensor_send(chan, uat_distance_sensor->bitmask_hor, uat_distance_sensor->dis_hor, uat_distance_sensor->bitmask_ver, uat_distance_sensor->dis_ver);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR, (const char *)uat_distance_sensor, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_distance_sensor_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t bitmask_hor, const uint16_t *dis_hor, uint8_t bitmask_ver, const uint16_t *dis_ver)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint8_t(buf, 20, bitmask_hor);
    _mav_put_uint8_t(buf, 21, bitmask_ver);
    _mav_put_uint16_t_array(buf, 0, dis_hor, 8);
    _mav_put_uint16_t_array(buf, 16, dis_ver, 2);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR, buf, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_CRC);
#else
    mavlink_uat_distance_sensor_t *packet = (mavlink_uat_distance_sensor_t *)msgbuf;
    packet->bitmask_hor = bitmask_hor;
    packet->bitmask_ver = bitmask_ver;
    mav_array_memcpy(packet->dis_hor, dis_hor, sizeof(uint16_t)*8);
    mav_array_memcpy(packet->dis_ver, dis_ver, sizeof(uint16_t)*2);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR, (const char *)packet, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_DISTANCE_SENSOR UNPACKING


/**
 * @brief Get field bitmask_hor from uat_distance_sensor message
 *
 * @return  bitmask[7:0] valid is true
 */
static inline uint8_t mavlink_msg_uat_distance_sensor_get_bitmask_hor(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  20);
}

/**
 * @brief Get field dis_hor from uat_distance_sensor message
 *
 * @return  Positive direction of x-axis is sector[0],each sector is 45 deg
 */
static inline uint16_t mavlink_msg_uat_distance_sensor_get_dis_hor(const mavlink_message_t* msg, uint16_t *dis_hor)
{
    return _MAV_RETURN_uint16_t_array(msg, dis_hor, 8,  0);
}

/**
 * @brief Get field bitmask_ver from uat_distance_sensor message
 *
 * @return   bitmask[1:0] valid is true  
 */
static inline uint8_t mavlink_msg_uat_distance_sensor_get_bitmask_ver(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  21);
}

/**
 * @brief Get field dis_ver from uat_distance_sensor message
 *
 * @return   down direction is sector[0] 
 */
static inline uint16_t mavlink_msg_uat_distance_sensor_get_dis_ver(const mavlink_message_t* msg, uint16_t *dis_ver)
{
    return _MAV_RETURN_uint16_t_array(msg, dis_ver, 2,  16);
}

/**
 * @brief Decode a uat_distance_sensor message into a struct
 *
 * @param msg The message to decode
 * @param uat_distance_sensor C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_distance_sensor_decode(const mavlink_message_t* msg, mavlink_uat_distance_sensor_t* uat_distance_sensor)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_distance_sensor_get_dis_hor(msg, uat_distance_sensor->dis_hor);
    mavlink_msg_uat_distance_sensor_get_dis_ver(msg, uat_distance_sensor->dis_ver);
    uat_distance_sensor->bitmask_hor = mavlink_msg_uat_distance_sensor_get_bitmask_hor(msg);
    uat_distance_sensor->bitmask_ver = mavlink_msg_uat_distance_sensor_get_bitmask_ver(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN? msg->len : MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN;
        memset(uat_distance_sensor, 0, MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_LEN);
    memcpy(uat_distance_sensor, _MAV_PAYLOAD(msg), len);
#endif
}
