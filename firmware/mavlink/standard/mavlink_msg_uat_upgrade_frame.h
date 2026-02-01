#pragma once
// MESSAGE UAT_UPGRADE_FRAME PACKING

#define MAVLINK_MSG_ID_UAT_UPGRADE_FRAME 226


typedef struct __mavlink_uat_upgrade_frame_t {
 uint32_t gcs_security_key; /*<  */
 uint32_t device_security_key; /*<  */
 uint8_t vaild_len; /*<  */
 uint8_t buffer[64]; /*<  */
} mavlink_uat_upgrade_frame_t;

#define MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN 73
#define MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_MIN_LEN 73
#define MAVLINK_MSG_ID_226_LEN 73
#define MAVLINK_MSG_ID_226_MIN_LEN 73

#define MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_CRC 95
#define MAVLINK_MSG_ID_226_CRC 95

#define MAVLINK_MSG_UAT_UPGRADE_FRAME_FIELD_BUFFER_LEN 64

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_UPGRADE_FRAME { \
    226, \
    "UAT_UPGRADE_FRAME", \
    4, \
    {  { "gcs_security_key", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_upgrade_frame_t, gcs_security_key) }, \
         { "device_security_key", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_uat_upgrade_frame_t, device_security_key) }, \
         { "vaild_len", NULL, MAVLINK_TYPE_UINT8_T, 0, 8, offsetof(mavlink_uat_upgrade_frame_t, vaild_len) }, \
         { "buffer", NULL, MAVLINK_TYPE_UINT8_T, 64, 9, offsetof(mavlink_uat_upgrade_frame_t, buffer) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_UPGRADE_FRAME { \
    "UAT_UPGRADE_FRAME", \
    4, \
    {  { "gcs_security_key", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_upgrade_frame_t, gcs_security_key) }, \
         { "device_security_key", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_uat_upgrade_frame_t, device_security_key) }, \
         { "vaild_len", NULL, MAVLINK_TYPE_UINT8_T, 0, 8, offsetof(mavlink_uat_upgrade_frame_t, vaild_len) }, \
         { "buffer", NULL, MAVLINK_TYPE_UINT8_T, 64, 9, offsetof(mavlink_uat_upgrade_frame_t, buffer) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_upgrade_frame message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param gcs_security_key  
 * @param device_security_key  
 * @param vaild_len  
 * @param buffer  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_upgrade_frame_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t gcs_security_key, uint32_t device_security_key, uint8_t vaild_len, const uint8_t *buffer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN];
    _mav_put_uint32_t(buf, 0, gcs_security_key);
    _mav_put_uint32_t(buf, 4, device_security_key);
    _mav_put_uint8_t(buf, 8, vaild_len);
    _mav_put_uint8_t_array(buf, 9, buffer, 64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN);
#else
    mavlink_uat_upgrade_frame_t packet;
    packet.gcs_security_key = gcs_security_key;
    packet.device_security_key = device_security_key;
    packet.vaild_len = vaild_len;
    mav_array_memcpy(packet.buffer, buffer, sizeof(uint8_t)*64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_UPGRADE_FRAME;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_MIN_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_CRC);
}

/**
 * @brief Pack a uat_upgrade_frame message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param gcs_security_key  
 * @param device_security_key  
 * @param vaild_len  
 * @param buffer  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_upgrade_frame_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t gcs_security_key,uint32_t device_security_key,uint8_t vaild_len,const uint8_t *buffer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN];
    _mav_put_uint32_t(buf, 0, gcs_security_key);
    _mav_put_uint32_t(buf, 4, device_security_key);
    _mav_put_uint8_t(buf, 8, vaild_len);
    _mav_put_uint8_t_array(buf, 9, buffer, 64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN);
#else
    mavlink_uat_upgrade_frame_t packet;
    packet.gcs_security_key = gcs_security_key;
    packet.device_security_key = device_security_key;
    packet.vaild_len = vaild_len;
    mav_array_memcpy(packet.buffer, buffer, sizeof(uint8_t)*64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_UPGRADE_FRAME;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_MIN_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_CRC);
}

/**
 * @brief Encode a uat_upgrade_frame struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_upgrade_frame C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_upgrade_frame_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_upgrade_frame_t* uat_upgrade_frame)
{
    return mavlink_msg_uat_upgrade_frame_pack(system_id, component_id, msg, uat_upgrade_frame->gcs_security_key, uat_upgrade_frame->device_security_key, uat_upgrade_frame->vaild_len, uat_upgrade_frame->buffer);
}

/**
 * @brief Encode a uat_upgrade_frame struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_upgrade_frame C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_upgrade_frame_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_upgrade_frame_t* uat_upgrade_frame)
{
    return mavlink_msg_uat_upgrade_frame_pack_chan(system_id, component_id, chan, msg, uat_upgrade_frame->gcs_security_key, uat_upgrade_frame->device_security_key, uat_upgrade_frame->vaild_len, uat_upgrade_frame->buffer);
}

/**
 * @brief Send a uat_upgrade_frame message
 * @param chan MAVLink channel to send the message
 *
 * @param gcs_security_key  
 * @param device_security_key  
 * @param vaild_len  
 * @param buffer  
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_upgrade_frame_send(mavlink_channel_t chan, uint32_t gcs_security_key, uint32_t device_security_key, uint8_t vaild_len, const uint8_t *buffer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN];
    _mav_put_uint32_t(buf, 0, gcs_security_key);
    _mav_put_uint32_t(buf, 4, device_security_key);
    _mav_put_uint8_t(buf, 8, vaild_len);
    _mav_put_uint8_t_array(buf, 9, buffer, 64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME, buf, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_MIN_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_CRC);
#else
    mavlink_uat_upgrade_frame_t packet;
    packet.gcs_security_key = gcs_security_key;
    packet.device_security_key = device_security_key;
    packet.vaild_len = vaild_len;
    mav_array_memcpy(packet.buffer, buffer, sizeof(uint8_t)*64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME, (const char *)&packet, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_MIN_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_CRC);
#endif
}

/**
 * @brief Send a uat_upgrade_frame message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_upgrade_frame_send_struct(mavlink_channel_t chan, const mavlink_uat_upgrade_frame_t* uat_upgrade_frame)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_upgrade_frame_send(chan, uat_upgrade_frame->gcs_security_key, uat_upgrade_frame->device_security_key, uat_upgrade_frame->vaild_len, uat_upgrade_frame->buffer);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME, (const char *)uat_upgrade_frame, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_MIN_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_upgrade_frame_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t gcs_security_key, uint32_t device_security_key, uint8_t vaild_len, const uint8_t *buffer)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, gcs_security_key);
    _mav_put_uint32_t(buf, 4, device_security_key);
    _mav_put_uint8_t(buf, 8, vaild_len);
    _mav_put_uint8_t_array(buf, 9, buffer, 64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME, buf, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_MIN_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_CRC);
#else
    mavlink_uat_upgrade_frame_t *packet = (mavlink_uat_upgrade_frame_t *)msgbuf;
    packet->gcs_security_key = gcs_security_key;
    packet->device_security_key = device_security_key;
    packet->vaild_len = vaild_len;
    mav_array_memcpy(packet->buffer, buffer, sizeof(uint8_t)*64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME, (const char *)packet, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_MIN_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_UPGRADE_FRAME UNPACKING


/**
 * @brief Get field gcs_security_key from uat_upgrade_frame message
 *
 * @return  
 */
static inline uint32_t mavlink_msg_uat_upgrade_frame_get_gcs_security_key(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field device_security_key from uat_upgrade_frame message
 *
 * @return  
 */
static inline uint32_t mavlink_msg_uat_upgrade_frame_get_device_security_key(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  4);
}

/**
 * @brief Get field vaild_len from uat_upgrade_frame message
 *
 * @return  
 */
static inline uint8_t mavlink_msg_uat_upgrade_frame_get_vaild_len(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  8);
}

/**
 * @brief Get field buffer from uat_upgrade_frame message
 *
 * @return  
 */
static inline uint16_t mavlink_msg_uat_upgrade_frame_get_buffer(const mavlink_message_t* msg, uint8_t *buffer)
{
    return _MAV_RETURN_uint8_t_array(msg, buffer, 64,  9);
}

/**
 * @brief Decode a uat_upgrade_frame message into a struct
 *
 * @param msg The message to decode
 * @param uat_upgrade_frame C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_upgrade_frame_decode(const mavlink_message_t* msg, mavlink_uat_upgrade_frame_t* uat_upgrade_frame)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_upgrade_frame->gcs_security_key = mavlink_msg_uat_upgrade_frame_get_gcs_security_key(msg);
    uat_upgrade_frame->device_security_key = mavlink_msg_uat_upgrade_frame_get_device_security_key(msg);
    uat_upgrade_frame->vaild_len = mavlink_msg_uat_upgrade_frame_get_vaild_len(msg);
    mavlink_msg_uat_upgrade_frame_get_buffer(msg, uat_upgrade_frame->buffer);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN? msg->len : MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN;
        memset(uat_upgrade_frame, 0, MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_LEN);
    memcpy(uat_upgrade_frame, _MAV_PAYLOAD(msg), len);
#endif
}
