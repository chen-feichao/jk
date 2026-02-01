#pragma once
// MESSAGE UAT_SYS_STATUS PACKING

#define MAVLINK_MSG_ID_UAT_SYS_STATUS 197


typedef struct __mavlink_uat_sys_status_t {
 uint64_t event_code1; /*<  A bit represents a message.*/
 uint64_t event_code2; /*<  A bit represents a message.*/
 uint64_t event_code3; /*<  A bit represents a message.*/
 uint64_t event_code4; /*<  A bit represents a message.*/
} mavlink_uat_sys_status_t;

#define MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN 32
#define MAVLINK_MSG_ID_UAT_SYS_STATUS_MIN_LEN 32
#define MAVLINK_MSG_ID_197_LEN 32
#define MAVLINK_MSG_ID_197_MIN_LEN 32

#define MAVLINK_MSG_ID_UAT_SYS_STATUS_CRC 82
#define MAVLINK_MSG_ID_197_CRC 82



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_SYS_STATUS { \
    197, \
    "UAT_SYS_STATUS", \
    4, \
    {  { "event_code1", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_uat_sys_status_t, event_code1) }, \
         { "event_code2", NULL, MAVLINK_TYPE_UINT64_T, 0, 8, offsetof(mavlink_uat_sys_status_t, event_code2) }, \
         { "event_code3", NULL, MAVLINK_TYPE_UINT64_T, 0, 16, offsetof(mavlink_uat_sys_status_t, event_code3) }, \
         { "event_code4", NULL, MAVLINK_TYPE_UINT64_T, 0, 24, offsetof(mavlink_uat_sys_status_t, event_code4) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_SYS_STATUS { \
    "UAT_SYS_STATUS", \
    4, \
    {  { "event_code1", NULL, MAVLINK_TYPE_UINT64_T, 0, 0, offsetof(mavlink_uat_sys_status_t, event_code1) }, \
         { "event_code2", NULL, MAVLINK_TYPE_UINT64_T, 0, 8, offsetof(mavlink_uat_sys_status_t, event_code2) }, \
         { "event_code3", NULL, MAVLINK_TYPE_UINT64_T, 0, 16, offsetof(mavlink_uat_sys_status_t, event_code3) }, \
         { "event_code4", NULL, MAVLINK_TYPE_UINT64_T, 0, 24, offsetof(mavlink_uat_sys_status_t, event_code4) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_sys_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param event_code1  A bit represents a message.
 * @param event_code2  A bit represents a message.
 * @param event_code3  A bit represents a message.
 * @param event_code4  A bit represents a message.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_sys_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint64_t event_code1, uint64_t event_code2, uint64_t event_code3, uint64_t event_code4)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN];
    _mav_put_uint64_t(buf, 0, event_code1);
    _mav_put_uint64_t(buf, 8, event_code2);
    _mav_put_uint64_t(buf, 16, event_code3);
    _mav_put_uint64_t(buf, 24, event_code4);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN);
#else
    mavlink_uat_sys_status_t packet;
    packet.event_code1 = event_code1;
    packet.event_code2 = event_code2;
    packet.event_code3 = event_code3;
    packet.event_code4 = event_code4;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_SYS_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_SYS_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_CRC);
}

/**
 * @brief Pack a uat_sys_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param event_code1  A bit represents a message.
 * @param event_code2  A bit represents a message.
 * @param event_code3  A bit represents a message.
 * @param event_code4  A bit represents a message.
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_sys_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint64_t event_code1,uint64_t event_code2,uint64_t event_code3,uint64_t event_code4)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN];
    _mav_put_uint64_t(buf, 0, event_code1);
    _mav_put_uint64_t(buf, 8, event_code2);
    _mav_put_uint64_t(buf, 16, event_code3);
    _mav_put_uint64_t(buf, 24, event_code4);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN);
#else
    mavlink_uat_sys_status_t packet;
    packet.event_code1 = event_code1;
    packet.event_code2 = event_code2;
    packet.event_code3 = event_code3;
    packet.event_code4 = event_code4;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_SYS_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_SYS_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_CRC);
}

/**
 * @brief Encode a uat_sys_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_sys_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_sys_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_sys_status_t* uat_sys_status)
{
    return mavlink_msg_uat_sys_status_pack(system_id, component_id, msg, uat_sys_status->event_code1, uat_sys_status->event_code2, uat_sys_status->event_code3, uat_sys_status->event_code4);
}

/**
 * @brief Encode a uat_sys_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_sys_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_sys_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_sys_status_t* uat_sys_status)
{
    return mavlink_msg_uat_sys_status_pack_chan(system_id, component_id, chan, msg, uat_sys_status->event_code1, uat_sys_status->event_code2, uat_sys_status->event_code3, uat_sys_status->event_code4);
}

/**
 * @brief Send a uat_sys_status message
 * @param chan MAVLink channel to send the message
 *
 * @param event_code1  A bit represents a message.
 * @param event_code2  A bit represents a message.
 * @param event_code3  A bit represents a message.
 * @param event_code4  A bit represents a message.
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_sys_status_send(mavlink_channel_t chan, uint64_t event_code1, uint64_t event_code2, uint64_t event_code3, uint64_t event_code4)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN];
    _mav_put_uint64_t(buf, 0, event_code1);
    _mav_put_uint64_t(buf, 8, event_code2);
    _mav_put_uint64_t(buf, 16, event_code3);
    _mav_put_uint64_t(buf, 24, event_code4);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_SYS_STATUS, buf, MAVLINK_MSG_ID_UAT_SYS_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_CRC);
#else
    mavlink_uat_sys_status_t packet;
    packet.event_code1 = event_code1;
    packet.event_code2 = event_code2;
    packet.event_code3 = event_code3;
    packet.event_code4 = event_code4;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_SYS_STATUS, (const char *)&packet, MAVLINK_MSG_ID_UAT_SYS_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_CRC);
#endif
}

/**
 * @brief Send a uat_sys_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_sys_status_send_struct(mavlink_channel_t chan, const mavlink_uat_sys_status_t* uat_sys_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_sys_status_send(chan, uat_sys_status->event_code1, uat_sys_status->event_code2, uat_sys_status->event_code3, uat_sys_status->event_code4);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_SYS_STATUS, (const char *)uat_sys_status, MAVLINK_MSG_ID_UAT_SYS_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_sys_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint64_t event_code1, uint64_t event_code2, uint64_t event_code3, uint64_t event_code4)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint64_t(buf, 0, event_code1);
    _mav_put_uint64_t(buf, 8, event_code2);
    _mav_put_uint64_t(buf, 16, event_code3);
    _mav_put_uint64_t(buf, 24, event_code4);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_SYS_STATUS, buf, MAVLINK_MSG_ID_UAT_SYS_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_CRC);
#else
    mavlink_uat_sys_status_t *packet = (mavlink_uat_sys_status_t *)msgbuf;
    packet->event_code1 = event_code1;
    packet->event_code2 = event_code2;
    packet->event_code3 = event_code3;
    packet->event_code4 = event_code4;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_SYS_STATUS, (const char *)packet, MAVLINK_MSG_ID_UAT_SYS_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN, MAVLINK_MSG_ID_UAT_SYS_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_SYS_STATUS UNPACKING


/**
 * @brief Get field event_code1 from uat_sys_status message
 *
 * @return  A bit represents a message.
 */
static inline uint64_t mavlink_msg_uat_sys_status_get_event_code1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  0);
}

/**
 * @brief Get field event_code2 from uat_sys_status message
 *
 * @return  A bit represents a message.
 */
static inline uint64_t mavlink_msg_uat_sys_status_get_event_code2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  8);
}

/**
 * @brief Get field event_code3 from uat_sys_status message
 *
 * @return  A bit represents a message.
 */
static inline uint64_t mavlink_msg_uat_sys_status_get_event_code3(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  16);
}

/**
 * @brief Get field event_code4 from uat_sys_status message
 *
 * @return  A bit represents a message.
 */
static inline uint64_t mavlink_msg_uat_sys_status_get_event_code4(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint64_t(msg,  24);
}

/**
 * @brief Decode a uat_sys_status message into a struct
 *
 * @param msg The message to decode
 * @param uat_sys_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_sys_status_decode(const mavlink_message_t* msg, mavlink_uat_sys_status_t* uat_sys_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_sys_status->event_code1 = mavlink_msg_uat_sys_status_get_event_code1(msg);
    uat_sys_status->event_code2 = mavlink_msg_uat_sys_status_get_event_code2(msg);
    uat_sys_status->event_code3 = mavlink_msg_uat_sys_status_get_event_code3(msg);
    uat_sys_status->event_code4 = mavlink_msg_uat_sys_status_get_event_code4(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN? msg->len : MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN;
        memset(uat_sys_status, 0, MAVLINK_MSG_ID_UAT_SYS_STATUS_LEN);
    memcpy(uat_sys_status, _MAV_PAYLOAD(msg), len);
#endif
}
