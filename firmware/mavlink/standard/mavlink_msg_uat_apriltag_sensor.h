#pragma once
// MESSAGE UAT_APRILTAG_SENSOR PACKING

#define MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR 188


typedef struct __mavlink_uat_apriltag_sensor_t {
 int16_t theta_x; /*< [radE2] theta is the angle between target and the vehicle along the vehicle body x-axis*/
 int16_t theta_y; /*< [radE2] theta is the angle between target and the vehicle along the vehicle body y-axis*/
 int16_t dis_x; /*<   the distance between target and the vehicle along the vehicle body x-axis */
 int16_t dis_y; /*<   the distance between target and the vehicle along the vehicle body y-axis */
 int16_t offset_yaw; /*<   Euler yaw angle between vehicle head relative to tag positive direction */
 uint8_t sensor_type; /*<  bitmask[7:0] valid is true*/
 uint8_t dis_vaild; /*<   true if the distance offset is valid*/
} mavlink_uat_apriltag_sensor_t;

#define MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN 12
#define MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_MIN_LEN 12
#define MAVLINK_MSG_ID_188_LEN 12
#define MAVLINK_MSG_ID_188_MIN_LEN 12

#define MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_CRC 187
#define MAVLINK_MSG_ID_188_CRC 187



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_APRILTAG_SENSOR { \
    188, \
    "UAT_APRILTAG_SENSOR", \
    7, \
    {  { "sensor_type", NULL, MAVLINK_TYPE_UINT8_T, 0, 10, offsetof(mavlink_uat_apriltag_sensor_t, sensor_type) }, \
         { "theta_x", NULL, MAVLINK_TYPE_INT16_T, 0, 0, offsetof(mavlink_uat_apriltag_sensor_t, theta_x) }, \
         { "theta_y", NULL, MAVLINK_TYPE_INT16_T, 0, 2, offsetof(mavlink_uat_apriltag_sensor_t, theta_y) }, \
         { "dis_vaild", NULL, MAVLINK_TYPE_UINT8_T, 0, 11, offsetof(mavlink_uat_apriltag_sensor_t, dis_vaild) }, \
         { "dis_x", NULL, MAVLINK_TYPE_INT16_T, 0, 4, offsetof(mavlink_uat_apriltag_sensor_t, dis_x) }, \
         { "dis_y", NULL, MAVLINK_TYPE_INT16_T, 0, 6, offsetof(mavlink_uat_apriltag_sensor_t, dis_y) }, \
         { "offset_yaw", NULL, MAVLINK_TYPE_INT16_T, 0, 8, offsetof(mavlink_uat_apriltag_sensor_t, offset_yaw) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_APRILTAG_SENSOR { \
    "UAT_APRILTAG_SENSOR", \
    7, \
    {  { "sensor_type", NULL, MAVLINK_TYPE_UINT8_T, 0, 10, offsetof(mavlink_uat_apriltag_sensor_t, sensor_type) }, \
         { "theta_x", NULL, MAVLINK_TYPE_INT16_T, 0, 0, offsetof(mavlink_uat_apriltag_sensor_t, theta_x) }, \
         { "theta_y", NULL, MAVLINK_TYPE_INT16_T, 0, 2, offsetof(mavlink_uat_apriltag_sensor_t, theta_y) }, \
         { "dis_vaild", NULL, MAVLINK_TYPE_UINT8_T, 0, 11, offsetof(mavlink_uat_apriltag_sensor_t, dis_vaild) }, \
         { "dis_x", NULL, MAVLINK_TYPE_INT16_T, 0, 4, offsetof(mavlink_uat_apriltag_sensor_t, dis_x) }, \
         { "dis_y", NULL, MAVLINK_TYPE_INT16_T, 0, 6, offsetof(mavlink_uat_apriltag_sensor_t, dis_y) }, \
         { "offset_yaw", NULL, MAVLINK_TYPE_INT16_T, 0, 8, offsetof(mavlink_uat_apriltag_sensor_t, offset_yaw) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_apriltag_sensor message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param sensor_type  bitmask[7:0] valid is true
 * @param theta_x [radE2] theta is the angle between target and the vehicle along the vehicle body x-axis
 * @param theta_y [radE2] theta is the angle between target and the vehicle along the vehicle body y-axis
 * @param dis_vaild   true if the distance offset is valid
 * @param dis_x   the distance between target and the vehicle along the vehicle body x-axis 
 * @param dis_y   the distance between target and the vehicle along the vehicle body y-axis 
 * @param offset_yaw   Euler yaw angle between vehicle head relative to tag positive direction 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_apriltag_sensor_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t sensor_type, int16_t theta_x, int16_t theta_y, uint8_t dis_vaild, int16_t dis_x, int16_t dis_y, int16_t offset_yaw)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN];
    _mav_put_int16_t(buf, 0, theta_x);
    _mav_put_int16_t(buf, 2, theta_y);
    _mav_put_int16_t(buf, 4, dis_x);
    _mav_put_int16_t(buf, 6, dis_y);
    _mav_put_int16_t(buf, 8, offset_yaw);
    _mav_put_uint8_t(buf, 10, sensor_type);
    _mav_put_uint8_t(buf, 11, dis_vaild);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN);
#else
    mavlink_uat_apriltag_sensor_t packet;
    packet.theta_x = theta_x;
    packet.theta_y = theta_y;
    packet.dis_x = dis_x;
    packet.dis_y = dis_y;
    packet.offset_yaw = offset_yaw;
    packet.sensor_type = sensor_type;
    packet.dis_vaild = dis_vaild;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_CRC);
}

/**
 * @brief Pack a uat_apriltag_sensor message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param sensor_type  bitmask[7:0] valid is true
 * @param theta_x [radE2] theta is the angle between target and the vehicle along the vehicle body x-axis
 * @param theta_y [radE2] theta is the angle between target and the vehicle along the vehicle body y-axis
 * @param dis_vaild   true if the distance offset is valid
 * @param dis_x   the distance between target and the vehicle along the vehicle body x-axis 
 * @param dis_y   the distance between target and the vehicle along the vehicle body y-axis 
 * @param offset_yaw   Euler yaw angle between vehicle head relative to tag positive direction 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_apriltag_sensor_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t sensor_type,int16_t theta_x,int16_t theta_y,uint8_t dis_vaild,int16_t dis_x,int16_t dis_y,int16_t offset_yaw)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN];
    _mav_put_int16_t(buf, 0, theta_x);
    _mav_put_int16_t(buf, 2, theta_y);
    _mav_put_int16_t(buf, 4, dis_x);
    _mav_put_int16_t(buf, 6, dis_y);
    _mav_put_int16_t(buf, 8, offset_yaw);
    _mav_put_uint8_t(buf, 10, sensor_type);
    _mav_put_uint8_t(buf, 11, dis_vaild);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN);
#else
    mavlink_uat_apriltag_sensor_t packet;
    packet.theta_x = theta_x;
    packet.theta_y = theta_y;
    packet.dis_x = dis_x;
    packet.dis_y = dis_y;
    packet.offset_yaw = offset_yaw;
    packet.sensor_type = sensor_type;
    packet.dis_vaild = dis_vaild;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_CRC);
}

/**
 * @brief Encode a uat_apriltag_sensor struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_apriltag_sensor C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_apriltag_sensor_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_apriltag_sensor_t* uat_apriltag_sensor)
{
    return mavlink_msg_uat_apriltag_sensor_pack(system_id, component_id, msg, uat_apriltag_sensor->sensor_type, uat_apriltag_sensor->theta_x, uat_apriltag_sensor->theta_y, uat_apriltag_sensor->dis_vaild, uat_apriltag_sensor->dis_x, uat_apriltag_sensor->dis_y, uat_apriltag_sensor->offset_yaw);
}

/**
 * @brief Encode a uat_apriltag_sensor struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_apriltag_sensor C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_apriltag_sensor_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_apriltag_sensor_t* uat_apriltag_sensor)
{
    return mavlink_msg_uat_apriltag_sensor_pack_chan(system_id, component_id, chan, msg, uat_apriltag_sensor->sensor_type, uat_apriltag_sensor->theta_x, uat_apriltag_sensor->theta_y, uat_apriltag_sensor->dis_vaild, uat_apriltag_sensor->dis_x, uat_apriltag_sensor->dis_y, uat_apriltag_sensor->offset_yaw);
}

/**
 * @brief Send a uat_apriltag_sensor message
 * @param chan MAVLink channel to send the message
 *
 * @param sensor_type  bitmask[7:0] valid is true
 * @param theta_x [radE2] theta is the angle between target and the vehicle along the vehicle body x-axis
 * @param theta_y [radE2] theta is the angle between target and the vehicle along the vehicle body y-axis
 * @param dis_vaild   true if the distance offset is valid
 * @param dis_x   the distance between target and the vehicle along the vehicle body x-axis 
 * @param dis_y   the distance between target and the vehicle along the vehicle body y-axis 
 * @param offset_yaw   Euler yaw angle between vehicle head relative to tag positive direction 
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_apriltag_sensor_send(mavlink_channel_t chan, uint8_t sensor_type, int16_t theta_x, int16_t theta_y, uint8_t dis_vaild, int16_t dis_x, int16_t dis_y, int16_t offset_yaw)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN];
    _mav_put_int16_t(buf, 0, theta_x);
    _mav_put_int16_t(buf, 2, theta_y);
    _mav_put_int16_t(buf, 4, dis_x);
    _mav_put_int16_t(buf, 6, dis_y);
    _mav_put_int16_t(buf, 8, offset_yaw);
    _mav_put_uint8_t(buf, 10, sensor_type);
    _mav_put_uint8_t(buf, 11, dis_vaild);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR, buf, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_CRC);
#else
    mavlink_uat_apriltag_sensor_t packet;
    packet.theta_x = theta_x;
    packet.theta_y = theta_y;
    packet.dis_x = dis_x;
    packet.dis_y = dis_y;
    packet.offset_yaw = offset_yaw;
    packet.sensor_type = sensor_type;
    packet.dis_vaild = dis_vaild;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR, (const char *)&packet, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_CRC);
#endif
}

/**
 * @brief Send a uat_apriltag_sensor message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_apriltag_sensor_send_struct(mavlink_channel_t chan, const mavlink_uat_apriltag_sensor_t* uat_apriltag_sensor)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_apriltag_sensor_send(chan, uat_apriltag_sensor->sensor_type, uat_apriltag_sensor->theta_x, uat_apriltag_sensor->theta_y, uat_apriltag_sensor->dis_vaild, uat_apriltag_sensor->dis_x, uat_apriltag_sensor->dis_y, uat_apriltag_sensor->offset_yaw);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR, (const char *)uat_apriltag_sensor, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_apriltag_sensor_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t sensor_type, int16_t theta_x, int16_t theta_y, uint8_t dis_vaild, int16_t dis_x, int16_t dis_y, int16_t offset_yaw)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_int16_t(buf, 0, theta_x);
    _mav_put_int16_t(buf, 2, theta_y);
    _mav_put_int16_t(buf, 4, dis_x);
    _mav_put_int16_t(buf, 6, dis_y);
    _mav_put_int16_t(buf, 8, offset_yaw);
    _mav_put_uint8_t(buf, 10, sensor_type);
    _mav_put_uint8_t(buf, 11, dis_vaild);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR, buf, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_CRC);
#else
    mavlink_uat_apriltag_sensor_t *packet = (mavlink_uat_apriltag_sensor_t *)msgbuf;
    packet->theta_x = theta_x;
    packet->theta_y = theta_y;
    packet->dis_x = dis_x;
    packet->dis_y = dis_y;
    packet->offset_yaw = offset_yaw;
    packet->sensor_type = sensor_type;
    packet->dis_vaild = dis_vaild;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR, (const char *)packet, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_MIN_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_APRILTAG_SENSOR UNPACKING


/**
 * @brief Get field sensor_type from uat_apriltag_sensor message
 *
 * @return  bitmask[7:0] valid is true
 */
static inline uint8_t mavlink_msg_uat_apriltag_sensor_get_sensor_type(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  10);
}

/**
 * @brief Get field theta_x from uat_apriltag_sensor message
 *
 * @return [radE2] theta is the angle between target and the vehicle along the vehicle body x-axis
 */
static inline int16_t mavlink_msg_uat_apriltag_sensor_get_theta_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  0);
}

/**
 * @brief Get field theta_y from uat_apriltag_sensor message
 *
 * @return [radE2] theta is the angle between target and the vehicle along the vehicle body y-axis
 */
static inline int16_t mavlink_msg_uat_apriltag_sensor_get_theta_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  2);
}

/**
 * @brief Get field dis_vaild from uat_apriltag_sensor message
 *
 * @return   true if the distance offset is valid
 */
static inline uint8_t mavlink_msg_uat_apriltag_sensor_get_dis_vaild(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  11);
}

/**
 * @brief Get field dis_x from uat_apriltag_sensor message
 *
 * @return   the distance between target and the vehicle along the vehicle body x-axis 
 */
static inline int16_t mavlink_msg_uat_apriltag_sensor_get_dis_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  4);
}

/**
 * @brief Get field dis_y from uat_apriltag_sensor message
 *
 * @return   the distance between target and the vehicle along the vehicle body y-axis 
 */
static inline int16_t mavlink_msg_uat_apriltag_sensor_get_dis_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  6);
}

/**
 * @brief Get field offset_yaw from uat_apriltag_sensor message
 *
 * @return   Euler yaw angle between vehicle head relative to tag positive direction 
 */
static inline int16_t mavlink_msg_uat_apriltag_sensor_get_offset_yaw(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  8);
}

/**
 * @brief Decode a uat_apriltag_sensor message into a struct
 *
 * @param msg The message to decode
 * @param uat_apriltag_sensor C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_apriltag_sensor_decode(const mavlink_message_t* msg, mavlink_uat_apriltag_sensor_t* uat_apriltag_sensor)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_apriltag_sensor->theta_x = mavlink_msg_uat_apriltag_sensor_get_theta_x(msg);
    uat_apriltag_sensor->theta_y = mavlink_msg_uat_apriltag_sensor_get_theta_y(msg);
    uat_apriltag_sensor->dis_x = mavlink_msg_uat_apriltag_sensor_get_dis_x(msg);
    uat_apriltag_sensor->dis_y = mavlink_msg_uat_apriltag_sensor_get_dis_y(msg);
    uat_apriltag_sensor->offset_yaw = mavlink_msg_uat_apriltag_sensor_get_offset_yaw(msg);
    uat_apriltag_sensor->sensor_type = mavlink_msg_uat_apriltag_sensor_get_sensor_type(msg);
    uat_apriltag_sensor->dis_vaild = mavlink_msg_uat_apriltag_sensor_get_dis_vaild(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN? msg->len : MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN;
        memset(uat_apriltag_sensor, 0, MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_LEN);
    memcpy(uat_apriltag_sensor, _MAV_PAYLOAD(msg), len);
#endif
}
