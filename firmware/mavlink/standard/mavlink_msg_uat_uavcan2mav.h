#pragma once
// MESSAGE UAT_UAVCAN2MAV PACKING

#define MAVLINK_MSG_ID_UAT_UAVCAN2MAV 181


typedef struct __mavlink_uat_uavcan2mav_t {
 uint32_t device_id; /*<  payload id*/
 uint8_t valid_len; /*<  valid length of buf*/
 uint8_t buf[64]; /*<  buf*/
} mavlink_uat_uavcan2mav_t;

#define MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN 69
#define MAVLINK_MSG_ID_UAT_UAVCAN2MAV_MIN_LEN 69
#define MAVLINK_MSG_ID_181_LEN 69
#define MAVLINK_MSG_ID_181_MIN_LEN 69

#define MAVLINK_MSG_ID_UAT_UAVCAN2MAV_CRC 35
#define MAVLINK_MSG_ID_181_CRC 35

#define MAVLINK_MSG_UAT_UAVCAN2MAV_FIELD_BUF_LEN 64

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_UAVCAN2MAV { \
    181, \
    "UAT_UAVCAN2MAV", \
    3, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_uavcan2mav_t, device_id) }, \
         { "valid_len", NULL, MAVLINK_TYPE_UINT8_T, 0, 4, offsetof(mavlink_uat_uavcan2mav_t, valid_len) }, \
         { "buf", NULL, MAVLINK_TYPE_UINT8_T, 64, 5, offsetof(mavlink_uat_uavcan2mav_t, buf) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_UAVCAN2MAV { \
    "UAT_UAVCAN2MAV", \
    3, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_uavcan2mav_t, device_id) }, \
         { "valid_len", NULL, MAVLINK_TYPE_UINT8_T, 0, 4, offsetof(mavlink_uat_uavcan2mav_t, valid_len) }, \
         { "buf", NULL, MAVLINK_TYPE_UINT8_T, 64, 5, offsetof(mavlink_uat_uavcan2mav_t, buf) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_uavcan2mav message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param device_id  payload id
 * @param valid_len  valid length of buf
 * @param buf  buf
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_uavcan2mav_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t device_id, uint8_t valid_len, const uint8_t *buf)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_uint8_t(buf, 4, valid_len);
    _mav_put_uint8_t_array(buf, 5, buf, 64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN);
#else
    mavlink_uat_uavcan2mav_t packet;
    packet.device_id = device_id;
    packet.valid_len = valid_len;
    mav_array_memcpy(packet.buf, buf, sizeof(uint8_t)*64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_UAVCAN2MAV;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_MIN_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_CRC);
}

/**
 * @brief Pack a uat_uavcan2mav message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param device_id  payload id
 * @param valid_len  valid length of buf
 * @param buf  buf
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_uavcan2mav_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t device_id,uint8_t valid_len,const uint8_t *buf)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_uint8_t(buf, 4, valid_len);
    _mav_put_uint8_t_array(buf, 5, buf, 64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN);
#else
    mavlink_uat_uavcan2mav_t packet;
    packet.device_id = device_id;
    packet.valid_len = valid_len;
    mav_array_memcpy(packet.buf, buf, sizeof(uint8_t)*64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_UAVCAN2MAV;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_MIN_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_CRC);
}

/**
 * @brief Encode a uat_uavcan2mav struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_uavcan2mav C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_uavcan2mav_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_uavcan2mav_t* uat_uavcan2mav)
{
    return mavlink_msg_uat_uavcan2mav_pack(system_id, component_id, msg, uat_uavcan2mav->device_id, uat_uavcan2mav->valid_len, uat_uavcan2mav->buf);
}

/**
 * @brief Encode a uat_uavcan2mav struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_uavcan2mav C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_uavcan2mav_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_uavcan2mav_t* uat_uavcan2mav)
{
    return mavlink_msg_uat_uavcan2mav_pack_chan(system_id, component_id, chan, msg, uat_uavcan2mav->device_id, uat_uavcan2mav->valid_len, uat_uavcan2mav->buf);
}

/**
 * @brief Send a uat_uavcan2mav message
 * @param chan MAVLink channel to send the message
 *
 * @param device_id  payload id
 * @param valid_len  valid length of buf
 * @param buf  buf
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_uavcan2mav_send(mavlink_channel_t chan, uint32_t device_id, uint8_t valid_len, const uint8_t *buf)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_uint8_t(buf, 4, valid_len);
    _mav_put_uint8_t_array(buf, 5, buf, 64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_UAVCAN2MAV, buf, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_MIN_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_CRC);
#else
    mavlink_uat_uavcan2mav_t packet;
    packet.device_id = device_id;
    packet.valid_len = valid_len;
    mav_array_memcpy(packet.buf, buf, sizeof(uint8_t)*64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_UAVCAN2MAV, (const char *)&packet, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_MIN_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_CRC);
#endif
}

/**
 * @brief Send a uat_uavcan2mav message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_uavcan2mav_send_struct(mavlink_channel_t chan, const mavlink_uat_uavcan2mav_t* uat_uavcan2mav)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_uavcan2mav_send(chan, uat_uavcan2mav->device_id, uat_uavcan2mav->valid_len, uat_uavcan2mav->buf);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_UAVCAN2MAV, (const char *)uat_uavcan2mav, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_MIN_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_uavcan2mav_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t device_id, uint8_t valid_len, const uint8_t *buf)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_uint8_t(buf, 4, valid_len);
    _mav_put_uint8_t_array(buf, 5, buf, 64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_UAVCAN2MAV, buf, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_MIN_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_CRC);
#else
    mavlink_uat_uavcan2mav_t *packet = (mavlink_uat_uavcan2mav_t *)msgbuf;
    packet->device_id = device_id;
    packet->valid_len = valid_len;
    mav_array_memcpy(packet->buf, buf, sizeof(uint8_t)*64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_UAVCAN2MAV, (const char *)packet, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_MIN_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_UAVCAN2MAV UNPACKING


/**
 * @brief Get field device_id from uat_uavcan2mav message
 *
 * @return  payload id
 */
static inline uint32_t mavlink_msg_uat_uavcan2mav_get_device_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field valid_len from uat_uavcan2mav message
 *
 * @return  valid length of buf
 */
static inline uint8_t mavlink_msg_uat_uavcan2mav_get_valid_len(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  4);
}

/**
 * @brief Get field buf from uat_uavcan2mav message
 *
 * @return  buf
 */
static inline uint16_t mavlink_msg_uat_uavcan2mav_get_buf(const mavlink_message_t* msg, uint8_t *buf)
{
    return _MAV_RETURN_uint8_t_array(msg, buf, 64,  5);
}

/**
 * @brief Decode a uat_uavcan2mav message into a struct
 *
 * @param msg The message to decode
 * @param uat_uavcan2mav C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_uavcan2mav_decode(const mavlink_message_t* msg, mavlink_uat_uavcan2mav_t* uat_uavcan2mav)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_uavcan2mav->device_id = mavlink_msg_uat_uavcan2mav_get_device_id(msg);
    uat_uavcan2mav->valid_len = mavlink_msg_uat_uavcan2mav_get_valid_len(msg);
    mavlink_msg_uat_uavcan2mav_get_buf(msg, uat_uavcan2mav->buf);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN? msg->len : MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN;
        memset(uat_uavcan2mav, 0, MAVLINK_MSG_ID_UAT_UAVCAN2MAV_LEN);
    memcpy(uat_uavcan2mav, _MAV_PAYLOAD(msg), len);
#endif
}
