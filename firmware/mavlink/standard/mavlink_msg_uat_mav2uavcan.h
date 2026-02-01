#pragma once
// MESSAGE UAT_MAV2UAVCAN PACKING

#define MAVLINK_MSG_ID_UAT_MAV2UAVCAN 180


typedef struct __mavlink_uat_mav2uavcan_t {
 uint32_t device_id[4]; /*<  target payload id*/
 uint8_t valid_len; /*<  valid length of buf*/
 uint8_t buf[64]; /*<  buf*/
} mavlink_uat_mav2uavcan_t;

#define MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN 81
#define MAVLINK_MSG_ID_UAT_MAV2UAVCAN_MIN_LEN 81
#define MAVLINK_MSG_ID_180_LEN 81
#define MAVLINK_MSG_ID_180_MIN_LEN 81

#define MAVLINK_MSG_ID_UAT_MAV2UAVCAN_CRC 142
#define MAVLINK_MSG_ID_180_CRC 142

#define MAVLINK_MSG_UAT_MAV2UAVCAN_FIELD_DEVICE_ID_LEN 4
#define MAVLINK_MSG_UAT_MAV2UAVCAN_FIELD_BUF_LEN 64

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_MAV2UAVCAN { \
    180, \
    "UAT_MAV2UAVCAN", \
    3, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 4, 0, offsetof(mavlink_uat_mav2uavcan_t, device_id) }, \
         { "valid_len", NULL, MAVLINK_TYPE_UINT8_T, 0, 16, offsetof(mavlink_uat_mav2uavcan_t, valid_len) }, \
         { "buf", NULL, MAVLINK_TYPE_UINT8_T, 64, 17, offsetof(mavlink_uat_mav2uavcan_t, buf) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_MAV2UAVCAN { \
    "UAT_MAV2UAVCAN", \
    3, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 4, 0, offsetof(mavlink_uat_mav2uavcan_t, device_id) }, \
         { "valid_len", NULL, MAVLINK_TYPE_UINT8_T, 0, 16, offsetof(mavlink_uat_mav2uavcan_t, valid_len) }, \
         { "buf", NULL, MAVLINK_TYPE_UINT8_T, 64, 17, offsetof(mavlink_uat_mav2uavcan_t, buf) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_mav2uavcan message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param device_id  target payload id
 * @param valid_len  valid length of buf
 * @param buf  buf
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_mav2uavcan_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               const uint32_t *device_id, uint8_t valid_len, const uint8_t *buf)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN];
    _mav_put_uint8_t(buf, 16, valid_len);
    _mav_put_uint32_t_array(buf, 0, device_id, 4);
    _mav_put_uint8_t_array(buf, 17, buf, 64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN);
#else
    mavlink_uat_mav2uavcan_t packet;
    packet.valid_len = valid_len;
    mav_array_memcpy(packet.device_id, device_id, sizeof(uint32_t)*4);
    mav_array_memcpy(packet.buf, buf, sizeof(uint8_t)*64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_MAV2UAVCAN;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_MIN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_CRC);
}

/**
 * @brief Pack a uat_mav2uavcan message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param device_id  target payload id
 * @param valid_len  valid length of buf
 * @param buf  buf
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_mav2uavcan_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   const uint32_t *device_id,uint8_t valid_len,const uint8_t *buf)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN];
    _mav_put_uint8_t(buf, 16, valid_len);
    _mav_put_uint32_t_array(buf, 0, device_id, 4);
    _mav_put_uint8_t_array(buf, 17, buf, 64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN);
#else
    mavlink_uat_mav2uavcan_t packet;
    packet.valid_len = valid_len;
    mav_array_memcpy(packet.device_id, device_id, sizeof(uint32_t)*4);
    mav_array_memcpy(packet.buf, buf, sizeof(uint8_t)*64);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_MAV2UAVCAN;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_MIN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_CRC);
}

/**
 * @brief Encode a uat_mav2uavcan struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_mav2uavcan C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_mav2uavcan_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_mav2uavcan_t* uat_mav2uavcan)
{
    return mavlink_msg_uat_mav2uavcan_pack(system_id, component_id, msg, uat_mav2uavcan->device_id, uat_mav2uavcan->valid_len, uat_mav2uavcan->buf);
}

/**
 * @brief Encode a uat_mav2uavcan struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_mav2uavcan C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_mav2uavcan_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_mav2uavcan_t* uat_mav2uavcan)
{
    return mavlink_msg_uat_mav2uavcan_pack_chan(system_id, component_id, chan, msg, uat_mav2uavcan->device_id, uat_mav2uavcan->valid_len, uat_mav2uavcan->buf);
}

/**
 * @brief Send a uat_mav2uavcan message
 * @param chan MAVLink channel to send the message
 *
 * @param device_id  target payload id
 * @param valid_len  valid length of buf
 * @param buf  buf
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_mav2uavcan_send(mavlink_channel_t chan, const uint32_t *device_id, uint8_t valid_len, const uint8_t *buf)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN];
    _mav_put_uint8_t(buf, 16, valid_len);
    _mav_put_uint32_t_array(buf, 0, device_id, 4);
    _mav_put_uint8_t_array(buf, 17, buf, 64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MAV2UAVCAN, buf, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_MIN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_CRC);
#else
    mavlink_uat_mav2uavcan_t packet;
    packet.valid_len = valid_len;
    mav_array_memcpy(packet.device_id, device_id, sizeof(uint32_t)*4);
    mav_array_memcpy(packet.buf, buf, sizeof(uint8_t)*64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MAV2UAVCAN, (const char *)&packet, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_MIN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_CRC);
#endif
}

/**
 * @brief Send a uat_mav2uavcan message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_mav2uavcan_send_struct(mavlink_channel_t chan, const mavlink_uat_mav2uavcan_t* uat_mav2uavcan)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_mav2uavcan_send(chan, uat_mav2uavcan->device_id, uat_mav2uavcan->valid_len, uat_mav2uavcan->buf);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MAV2UAVCAN, (const char *)uat_mav2uavcan, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_MIN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_mav2uavcan_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  const uint32_t *device_id, uint8_t valid_len, const uint8_t *buf)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint8_t(buf, 16, valid_len);
    _mav_put_uint32_t_array(buf, 0, device_id, 4);
    _mav_put_uint8_t_array(buf, 17, buf, 64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MAV2UAVCAN, buf, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_MIN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_CRC);
#else
    mavlink_uat_mav2uavcan_t *packet = (mavlink_uat_mav2uavcan_t *)msgbuf;
    packet->valid_len = valid_len;
    mav_array_memcpy(packet->device_id, device_id, sizeof(uint32_t)*4);
    mav_array_memcpy(packet->buf, buf, sizeof(uint8_t)*64);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MAV2UAVCAN, (const char *)packet, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_MIN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_MAV2UAVCAN UNPACKING


/**
 * @brief Get field device_id from uat_mav2uavcan message
 *
 * @return  target payload id
 */
static inline uint16_t mavlink_msg_uat_mav2uavcan_get_device_id(const mavlink_message_t* msg, uint32_t *device_id)
{
    return _MAV_RETURN_uint32_t_array(msg, device_id, 4,  0);
}

/**
 * @brief Get field valid_len from uat_mav2uavcan message
 *
 * @return  valid length of buf
 */
static inline uint8_t mavlink_msg_uat_mav2uavcan_get_valid_len(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  16);
}

/**
 * @brief Get field buf from uat_mav2uavcan message
 *
 * @return  buf
 */
static inline uint16_t mavlink_msg_uat_mav2uavcan_get_buf(const mavlink_message_t* msg, uint8_t *buf)
{
    return _MAV_RETURN_uint8_t_array(msg, buf, 64,  17);
}

/**
 * @brief Decode a uat_mav2uavcan message into a struct
 *
 * @param msg The message to decode
 * @param uat_mav2uavcan C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_mav2uavcan_decode(const mavlink_message_t* msg, mavlink_uat_mav2uavcan_t* uat_mav2uavcan)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_mav2uavcan_get_device_id(msg, uat_mav2uavcan->device_id);
    uat_mav2uavcan->valid_len = mavlink_msg_uat_mav2uavcan_get_valid_len(msg);
    mavlink_msg_uat_mav2uavcan_get_buf(msg, uat_mav2uavcan->buf);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN? msg->len : MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN;
        memset(uat_mav2uavcan, 0, MAVLINK_MSG_ID_UAT_MAV2UAVCAN_LEN);
    memcpy(uat_mav2uavcan, _MAV_PAYLOAD(msg), len);
#endif
}
