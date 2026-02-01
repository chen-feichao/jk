#pragma once
// MESSAGE HIL_LIDAR PACKING

#define MAVLINK_MSG_ID_HIL_LIDAR 90


typedef struct __mavlink_hil_lidar_t {
 uint16_t distance[36]; /*< [cm] Distance*/
} mavlink_hil_lidar_t;

#define MAVLINK_MSG_ID_HIL_LIDAR_LEN 72
#define MAVLINK_MSG_ID_HIL_LIDAR_MIN_LEN 72
#define MAVLINK_MSG_ID_90_LEN 72
#define MAVLINK_MSG_ID_90_MIN_LEN 72

#define MAVLINK_MSG_ID_HIL_LIDAR_CRC 109
#define MAVLINK_MSG_ID_90_CRC 109

#define MAVLINK_MSG_HIL_LIDAR_FIELD_DISTANCE_LEN 36

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_HIL_LIDAR { \
    90, \
    "HIL_LIDAR", \
    1, \
    {  { "distance", NULL, MAVLINK_TYPE_UINT16_T, 36, 0, offsetof(mavlink_hil_lidar_t, distance) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_HIL_LIDAR { \
    "HIL_LIDAR", \
    1, \
    {  { "distance", NULL, MAVLINK_TYPE_UINT16_T, 36, 0, offsetof(mavlink_hil_lidar_t, distance) }, \
         } \
}
#endif

/**
 * @brief Pack a hil_lidar message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param distance [cm] Distance
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hil_lidar_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               const uint16_t *distance)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HIL_LIDAR_LEN];

    _mav_put_uint16_t_array(buf, 0, distance, 36);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HIL_LIDAR_LEN);
#else
    mavlink_hil_lidar_t packet;

    mav_array_memcpy(packet.distance, distance, sizeof(uint16_t)*36);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HIL_LIDAR_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HIL_LIDAR;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_HIL_LIDAR_MIN_LEN, MAVLINK_MSG_ID_HIL_LIDAR_LEN, MAVLINK_MSG_ID_HIL_LIDAR_CRC);
}

/**
 * @brief Pack a hil_lidar message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param distance [cm] Distance
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_hil_lidar_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   const uint16_t *distance)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HIL_LIDAR_LEN];

    _mav_put_uint16_t_array(buf, 0, distance, 36);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_HIL_LIDAR_LEN);
#else
    mavlink_hil_lidar_t packet;

    mav_array_memcpy(packet.distance, distance, sizeof(uint16_t)*36);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_HIL_LIDAR_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_HIL_LIDAR;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_HIL_LIDAR_MIN_LEN, MAVLINK_MSG_ID_HIL_LIDAR_LEN, MAVLINK_MSG_ID_HIL_LIDAR_CRC);
}

/**
 * @brief Encode a hil_lidar struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param hil_lidar C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hil_lidar_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_hil_lidar_t* hil_lidar)
{
    return mavlink_msg_hil_lidar_pack(system_id, component_id, msg, hil_lidar->distance);
}

/**
 * @brief Encode a hil_lidar struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param hil_lidar C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_hil_lidar_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_hil_lidar_t* hil_lidar)
{
    return mavlink_msg_hil_lidar_pack_chan(system_id, component_id, chan, msg, hil_lidar->distance);
}

/**
 * @brief Send a hil_lidar message
 * @param chan MAVLink channel to send the message
 *
 * @param distance [cm] Distance
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_hil_lidar_send(mavlink_channel_t chan, const uint16_t *distance)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_HIL_LIDAR_LEN];

    _mav_put_uint16_t_array(buf, 0, distance, 36);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HIL_LIDAR, buf, MAVLINK_MSG_ID_HIL_LIDAR_MIN_LEN, MAVLINK_MSG_ID_HIL_LIDAR_LEN, MAVLINK_MSG_ID_HIL_LIDAR_CRC);
#else
    mavlink_hil_lidar_t packet;

    mav_array_memcpy(packet.distance, distance, sizeof(uint16_t)*36);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HIL_LIDAR, (const char *)&packet, MAVLINK_MSG_ID_HIL_LIDAR_MIN_LEN, MAVLINK_MSG_ID_HIL_LIDAR_LEN, MAVLINK_MSG_ID_HIL_LIDAR_CRC);
#endif
}

/**
 * @brief Send a hil_lidar message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_hil_lidar_send_struct(mavlink_channel_t chan, const mavlink_hil_lidar_t* hil_lidar)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hil_lidar_send(chan, hil_lidar->distance);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HIL_LIDAR, (const char *)hil_lidar, MAVLINK_MSG_ID_HIL_LIDAR_MIN_LEN, MAVLINK_MSG_ID_HIL_LIDAR_LEN, MAVLINK_MSG_ID_HIL_LIDAR_CRC);
#endif
}

#if MAVLINK_MSG_ID_HIL_LIDAR_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_hil_lidar_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  const uint16_t *distance)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;

    _mav_put_uint16_t_array(buf, 0, distance, 36);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HIL_LIDAR, buf, MAVLINK_MSG_ID_HIL_LIDAR_MIN_LEN, MAVLINK_MSG_ID_HIL_LIDAR_LEN, MAVLINK_MSG_ID_HIL_LIDAR_CRC);
#else
    mavlink_hil_lidar_t *packet = (mavlink_hil_lidar_t *)msgbuf;

    mav_array_memcpy(packet->distance, distance, sizeof(uint16_t)*36);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_HIL_LIDAR, (const char *)packet, MAVLINK_MSG_ID_HIL_LIDAR_MIN_LEN, MAVLINK_MSG_ID_HIL_LIDAR_LEN, MAVLINK_MSG_ID_HIL_LIDAR_CRC);
#endif
}
#endif

#endif

// MESSAGE HIL_LIDAR UNPACKING


/**
 * @brief Get field distance from hil_lidar message
 *
 * @return [cm] Distance
 */
static inline uint16_t mavlink_msg_hil_lidar_get_distance(const mavlink_message_t* msg, uint16_t *distance)
{
    return _MAV_RETURN_uint16_t_array(msg, distance, 36,  0);
}

/**
 * @brief Decode a hil_lidar message into a struct
 *
 * @param msg The message to decode
 * @param hil_lidar C-struct to decode the message contents into
 */
static inline void mavlink_msg_hil_lidar_decode(const mavlink_message_t* msg, mavlink_hil_lidar_t* hil_lidar)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_hil_lidar_get_distance(msg, hil_lidar->distance);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_HIL_LIDAR_LEN? msg->len : MAVLINK_MSG_ID_HIL_LIDAR_LEN;
        memset(hil_lidar, 0, MAVLINK_MSG_ID_HIL_LIDAR_LEN);
    memcpy(hil_lidar, _MAV_PAYLOAD(msg), len);
#endif
}
