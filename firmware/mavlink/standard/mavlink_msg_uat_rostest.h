#pragma once
// MESSAGE UAT_ROSTEST PACKING

#define MAVLINK_MSG_ID_UAT_ROSTEST 227


typedef struct __mavlink_uat_rostest_t {
 uint8_t cmd; /*<  */
} mavlink_uat_rostest_t;

#define MAVLINK_MSG_ID_UAT_ROSTEST_LEN 1
#define MAVLINK_MSG_ID_UAT_ROSTEST_MIN_LEN 1
#define MAVLINK_MSG_ID_227_LEN 1
#define MAVLINK_MSG_ID_227_MIN_LEN 1

#define MAVLINK_MSG_ID_UAT_ROSTEST_CRC 237
#define MAVLINK_MSG_ID_227_CRC 237



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_ROSTEST { \
    227, \
    "UAT_ROSTEST", \
    1, \
    {  { "cmd", NULL, MAVLINK_TYPE_UINT8_T, 0, 0, offsetof(mavlink_uat_rostest_t, cmd) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_ROSTEST { \
    "UAT_ROSTEST", \
    1, \
    {  { "cmd", NULL, MAVLINK_TYPE_UINT8_T, 0, 0, offsetof(mavlink_uat_rostest_t, cmd) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_rostest message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param cmd  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_rostest_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t cmd)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_ROSTEST_LEN];
    _mav_put_uint8_t(buf, 0, cmd);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_ROSTEST_LEN);
#else
    mavlink_uat_rostest_t packet;
    packet.cmd = cmd;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_ROSTEST_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_ROSTEST;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_ROSTEST_MIN_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_CRC);
}

/**
 * @brief Pack a uat_rostest message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param cmd  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_rostest_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t cmd)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_ROSTEST_LEN];
    _mav_put_uint8_t(buf, 0, cmd);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_ROSTEST_LEN);
#else
    mavlink_uat_rostest_t packet;
    packet.cmd = cmd;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_ROSTEST_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_ROSTEST;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_ROSTEST_MIN_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_CRC);
}

/**
 * @brief Encode a uat_rostest struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_rostest C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_rostest_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_rostest_t* uat_rostest)
{
    return mavlink_msg_uat_rostest_pack(system_id, component_id, msg, uat_rostest->cmd);
}

/**
 * @brief Encode a uat_rostest struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_rostest C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_rostest_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_rostest_t* uat_rostest)
{
    return mavlink_msg_uat_rostest_pack_chan(system_id, component_id, chan, msg, uat_rostest->cmd);
}

/**
 * @brief Send a uat_rostest message
 * @param chan MAVLink channel to send the message
 *
 * @param cmd  
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_rostest_send(mavlink_channel_t chan, uint8_t cmd)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_ROSTEST_LEN];
    _mav_put_uint8_t(buf, 0, cmd);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_ROSTEST, buf, MAVLINK_MSG_ID_UAT_ROSTEST_MIN_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_CRC);
#else
    mavlink_uat_rostest_t packet;
    packet.cmd = cmd;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_ROSTEST, (const char *)&packet, MAVLINK_MSG_ID_UAT_ROSTEST_MIN_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_CRC);
#endif
}

/**
 * @brief Send a uat_rostest message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_rostest_send_struct(mavlink_channel_t chan, const mavlink_uat_rostest_t* uat_rostest)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_rostest_send(chan, uat_rostest->cmd);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_ROSTEST, (const char *)uat_rostest, MAVLINK_MSG_ID_UAT_ROSTEST_MIN_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_ROSTEST_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_rostest_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t cmd)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint8_t(buf, 0, cmd);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_ROSTEST, buf, MAVLINK_MSG_ID_UAT_ROSTEST_MIN_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_CRC);
#else
    mavlink_uat_rostest_t *packet = (mavlink_uat_rostest_t *)msgbuf;
    packet->cmd = cmd;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_ROSTEST, (const char *)packet, MAVLINK_MSG_ID_UAT_ROSTEST_MIN_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_LEN, MAVLINK_MSG_ID_UAT_ROSTEST_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_ROSTEST UNPACKING


/**
 * @brief Get field cmd from uat_rostest message
 *
 * @return  
 */
static inline uint8_t mavlink_msg_uat_rostest_get_cmd(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  0);
}

/**
 * @brief Decode a uat_rostest message into a struct
 *
 * @param msg The message to decode
 * @param uat_rostest C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_rostest_decode(const mavlink_message_t* msg, mavlink_uat_rostest_t* uat_rostest)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_rostest->cmd = mavlink_msg_uat_rostest_get_cmd(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_ROSTEST_LEN? msg->len : MAVLINK_MSG_ID_UAT_ROSTEST_LEN;
        memset(uat_rostest, 0, MAVLINK_MSG_ID_UAT_ROSTEST_LEN);
    memcpy(uat_rostest, _MAV_PAYLOAD(msg), len);
#endif
}
