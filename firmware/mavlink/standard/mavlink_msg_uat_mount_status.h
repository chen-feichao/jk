#pragma once
// MESSAGE UAT_MOUNT_STATUS PACKING

#define MAVLINK_MSG_ID_UAT_MOUNT_STATUS 184


typedef struct __mavlink_uat_mount_status_t {
 uint32_t device_id; /*<  payload id*/
 int16_t pitch; /*<  Empty */
 int16_t roll; /*<  Empty */
 int16_t yaw; /*<  Empty */
 uint8_t mount_mode; /*<  reference enum UAT_MOUNT_MODE */
} mavlink_uat_mount_status_t;

#define MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN 11
#define MAVLINK_MSG_ID_UAT_MOUNT_STATUS_MIN_LEN 11
#define MAVLINK_MSG_ID_184_LEN 11
#define MAVLINK_MSG_ID_184_MIN_LEN 11

#define MAVLINK_MSG_ID_UAT_MOUNT_STATUS_CRC 60
#define MAVLINK_MSG_ID_184_CRC 60



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_MOUNT_STATUS { \
    184, \
    "UAT_MOUNT_STATUS", \
    5, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_mount_status_t, device_id) }, \
         { "pitch", NULL, MAVLINK_TYPE_INT16_T, 0, 4, offsetof(mavlink_uat_mount_status_t, pitch) }, \
         { "roll", NULL, MAVLINK_TYPE_INT16_T, 0, 6, offsetof(mavlink_uat_mount_status_t, roll) }, \
         { "yaw", NULL, MAVLINK_TYPE_INT16_T, 0, 8, offsetof(mavlink_uat_mount_status_t, yaw) }, \
         { "mount_mode", NULL, MAVLINK_TYPE_UINT8_T, 0, 10, offsetof(mavlink_uat_mount_status_t, mount_mode) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_MOUNT_STATUS { \
    "UAT_MOUNT_STATUS", \
    5, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_mount_status_t, device_id) }, \
         { "pitch", NULL, MAVLINK_TYPE_INT16_T, 0, 4, offsetof(mavlink_uat_mount_status_t, pitch) }, \
         { "roll", NULL, MAVLINK_TYPE_INT16_T, 0, 6, offsetof(mavlink_uat_mount_status_t, roll) }, \
         { "yaw", NULL, MAVLINK_TYPE_INT16_T, 0, 8, offsetof(mavlink_uat_mount_status_t, yaw) }, \
         { "mount_mode", NULL, MAVLINK_TYPE_UINT8_T, 0, 10, offsetof(mavlink_uat_mount_status_t, mount_mode) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_mount_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param device_id  payload id
 * @param pitch  Empty 
 * @param roll  Empty 
 * @param yaw  Empty 
 * @param mount_mode  reference enum UAT_MOUNT_MODE 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_mount_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t device_id, int16_t pitch, int16_t roll, int16_t yaw, uint8_t mount_mode)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_int16_t(buf, 4, pitch);
    _mav_put_int16_t(buf, 6, roll);
    _mav_put_int16_t(buf, 8, yaw);
    _mav_put_uint8_t(buf, 10, mount_mode);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN);
#else
    mavlink_uat_mount_status_t packet;
    packet.device_id = device_id;
    packet.pitch = pitch;
    packet.roll = roll;
    packet.yaw = yaw;
    packet.mount_mode = mount_mode;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_MOUNT_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_CRC);
}

/**
 * @brief Pack a uat_mount_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param device_id  payload id
 * @param pitch  Empty 
 * @param roll  Empty 
 * @param yaw  Empty 
 * @param mount_mode  reference enum UAT_MOUNT_MODE 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_mount_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t device_id,int16_t pitch,int16_t roll,int16_t yaw,uint8_t mount_mode)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_int16_t(buf, 4, pitch);
    _mav_put_int16_t(buf, 6, roll);
    _mav_put_int16_t(buf, 8, yaw);
    _mav_put_uint8_t(buf, 10, mount_mode);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN);
#else
    mavlink_uat_mount_status_t packet;
    packet.device_id = device_id;
    packet.pitch = pitch;
    packet.roll = roll;
    packet.yaw = yaw;
    packet.mount_mode = mount_mode;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_MOUNT_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_CRC);
}

/**
 * @brief Encode a uat_mount_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_mount_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_mount_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_mount_status_t* uat_mount_status)
{
    return mavlink_msg_uat_mount_status_pack(system_id, component_id, msg, uat_mount_status->device_id, uat_mount_status->pitch, uat_mount_status->roll, uat_mount_status->yaw, uat_mount_status->mount_mode);
}

/**
 * @brief Encode a uat_mount_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_mount_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_mount_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_mount_status_t* uat_mount_status)
{
    return mavlink_msg_uat_mount_status_pack_chan(system_id, component_id, chan, msg, uat_mount_status->device_id, uat_mount_status->pitch, uat_mount_status->roll, uat_mount_status->yaw, uat_mount_status->mount_mode);
}

/**
 * @brief Send a uat_mount_status message
 * @param chan MAVLink channel to send the message
 *
 * @param device_id  payload id
 * @param pitch  Empty 
 * @param roll  Empty 
 * @param yaw  Empty 
 * @param mount_mode  reference enum UAT_MOUNT_MODE 
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_mount_status_send(mavlink_channel_t chan, uint32_t device_id, int16_t pitch, int16_t roll, int16_t yaw, uint8_t mount_mode)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_int16_t(buf, 4, pitch);
    _mav_put_int16_t(buf, 6, roll);
    _mav_put_int16_t(buf, 8, yaw);
    _mav_put_uint8_t(buf, 10, mount_mode);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MOUNT_STATUS, buf, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_CRC);
#else
    mavlink_uat_mount_status_t packet;
    packet.device_id = device_id;
    packet.pitch = pitch;
    packet.roll = roll;
    packet.yaw = yaw;
    packet.mount_mode = mount_mode;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MOUNT_STATUS, (const char *)&packet, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_CRC);
#endif
}

/**
 * @brief Send a uat_mount_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_mount_status_send_struct(mavlink_channel_t chan, const mavlink_uat_mount_status_t* uat_mount_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_mount_status_send(chan, uat_mount_status->device_id, uat_mount_status->pitch, uat_mount_status->roll, uat_mount_status->yaw, uat_mount_status->mount_mode);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MOUNT_STATUS, (const char *)uat_mount_status, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_mount_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t device_id, int16_t pitch, int16_t roll, int16_t yaw, uint8_t mount_mode)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_int16_t(buf, 4, pitch);
    _mav_put_int16_t(buf, 6, roll);
    _mav_put_int16_t(buf, 8, yaw);
    _mav_put_uint8_t(buf, 10, mount_mode);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MOUNT_STATUS, buf, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_CRC);
#else
    mavlink_uat_mount_status_t *packet = (mavlink_uat_mount_status_t *)msgbuf;
    packet->device_id = device_id;
    packet->pitch = pitch;
    packet->roll = roll;
    packet->yaw = yaw;
    packet->mount_mode = mount_mode;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MOUNT_STATUS, (const char *)packet, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_MOUNT_STATUS UNPACKING


/**
 * @brief Get field device_id from uat_mount_status message
 *
 * @return  payload id
 */
static inline uint32_t mavlink_msg_uat_mount_status_get_device_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field pitch from uat_mount_status message
 *
 * @return  Empty 
 */
static inline int16_t mavlink_msg_uat_mount_status_get_pitch(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  4);
}

/**
 * @brief Get field roll from uat_mount_status message
 *
 * @return  Empty 
 */
static inline int16_t mavlink_msg_uat_mount_status_get_roll(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  6);
}

/**
 * @brief Get field yaw from uat_mount_status message
 *
 * @return  Empty 
 */
static inline int16_t mavlink_msg_uat_mount_status_get_yaw(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  8);
}

/**
 * @brief Get field mount_mode from uat_mount_status message
 *
 * @return  reference enum UAT_MOUNT_MODE 
 */
static inline uint8_t mavlink_msg_uat_mount_status_get_mount_mode(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  10);
}

/**
 * @brief Decode a uat_mount_status message into a struct
 *
 * @param msg The message to decode
 * @param uat_mount_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_mount_status_decode(const mavlink_message_t* msg, mavlink_uat_mount_status_t* uat_mount_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_mount_status->device_id = mavlink_msg_uat_mount_status_get_device_id(msg);
    uat_mount_status->pitch = mavlink_msg_uat_mount_status_get_pitch(msg);
    uat_mount_status->roll = mavlink_msg_uat_mount_status_get_roll(msg);
    uat_mount_status->yaw = mavlink_msg_uat_mount_status_get_yaw(msg);
    uat_mount_status->mount_mode = mavlink_msg_uat_mount_status_get_mount_mode(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN? msg->len : MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN;
        memset(uat_mount_status, 0, MAVLINK_MSG_ID_UAT_MOUNT_STATUS_LEN);
    memcpy(uat_mount_status, _MAV_PAYLOAD(msg), len);
#endif
}
