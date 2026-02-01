#pragma once
// MESSAGE UAT_GAUSS PACKING

#define MAVLINK_MSG_ID_UAT_GAUSS 194


typedef struct __mavlink_uat_gauss_t {
 int32_t vehilce_x; /*<  projection x*/
 int32_t vehilce_y; /*<  projection y */
 int32_t target_x; /*<  projection x*/
 int32_t target_y; /*<  projection y */
 uint8_t bitmask_hor; /*<  bit[0]:vehicle_pos  bit[1]:target_pos*/
 int8_t vehicle_deg6_zoom; /*<  vehicle_deg6_zoom x*/
 int8_t target_deg6_zoom; /*<  target_deg6_zoom x*/
} mavlink_uat_gauss_t;

#define MAVLINK_MSG_ID_UAT_GAUSS_LEN 19
#define MAVLINK_MSG_ID_UAT_GAUSS_MIN_LEN 19
#define MAVLINK_MSG_ID_194_LEN 19
#define MAVLINK_MSG_ID_194_MIN_LEN 19

#define MAVLINK_MSG_ID_UAT_GAUSS_CRC 84
#define MAVLINK_MSG_ID_194_CRC 84



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_GAUSS { \
    194, \
    "UAT_GAUSS", \
    7, \
    {  { "bitmask_hor", NULL, MAVLINK_TYPE_UINT8_T, 0, 16, offsetof(mavlink_uat_gauss_t, bitmask_hor) }, \
         { "vehicle_deg6_zoom", NULL, MAVLINK_TYPE_INT8_T, 0, 17, offsetof(mavlink_uat_gauss_t, vehicle_deg6_zoom) }, \
         { "vehilce_x", NULL, MAVLINK_TYPE_INT32_T, 0, 0, offsetof(mavlink_uat_gauss_t, vehilce_x) }, \
         { "vehilce_y", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_uat_gauss_t, vehilce_y) }, \
         { "target_deg6_zoom", NULL, MAVLINK_TYPE_INT8_T, 0, 18, offsetof(mavlink_uat_gauss_t, target_deg6_zoom) }, \
         { "target_x", NULL, MAVLINK_TYPE_INT32_T, 0, 8, offsetof(mavlink_uat_gauss_t, target_x) }, \
         { "target_y", NULL, MAVLINK_TYPE_INT32_T, 0, 12, offsetof(mavlink_uat_gauss_t, target_y) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_GAUSS { \
    "UAT_GAUSS", \
    7, \
    {  { "bitmask_hor", NULL, MAVLINK_TYPE_UINT8_T, 0, 16, offsetof(mavlink_uat_gauss_t, bitmask_hor) }, \
         { "vehicle_deg6_zoom", NULL, MAVLINK_TYPE_INT8_T, 0, 17, offsetof(mavlink_uat_gauss_t, vehicle_deg6_zoom) }, \
         { "vehilce_x", NULL, MAVLINK_TYPE_INT32_T, 0, 0, offsetof(mavlink_uat_gauss_t, vehilce_x) }, \
         { "vehilce_y", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_uat_gauss_t, vehilce_y) }, \
         { "target_deg6_zoom", NULL, MAVLINK_TYPE_INT8_T, 0, 18, offsetof(mavlink_uat_gauss_t, target_deg6_zoom) }, \
         { "target_x", NULL, MAVLINK_TYPE_INT32_T, 0, 8, offsetof(mavlink_uat_gauss_t, target_x) }, \
         { "target_y", NULL, MAVLINK_TYPE_INT32_T, 0, 12, offsetof(mavlink_uat_gauss_t, target_y) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_gauss message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param bitmask_hor  bit[0]:vehicle_pos  bit[1]:target_pos
 * @param vehicle_deg6_zoom  vehicle_deg6_zoom x
 * @param vehilce_x  projection x
 * @param vehilce_y  projection y 
 * @param target_deg6_zoom  target_deg6_zoom x
 * @param target_x  projection x
 * @param target_y  projection y 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_gauss_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t bitmask_hor, int8_t vehicle_deg6_zoom, int32_t vehilce_x, int32_t vehilce_y, int8_t target_deg6_zoom, int32_t target_x, int32_t target_y)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_GAUSS_LEN];
    _mav_put_int32_t(buf, 0, vehilce_x);
    _mav_put_int32_t(buf, 4, vehilce_y);
    _mav_put_int32_t(buf, 8, target_x);
    _mav_put_int32_t(buf, 12, target_y);
    _mav_put_uint8_t(buf, 16, bitmask_hor);
    _mav_put_int8_t(buf, 17, vehicle_deg6_zoom);
    _mav_put_int8_t(buf, 18, target_deg6_zoom);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_GAUSS_LEN);
#else
    mavlink_uat_gauss_t packet;
    packet.vehilce_x = vehilce_x;
    packet.vehilce_y = vehilce_y;
    packet.target_x = target_x;
    packet.target_y = target_y;
    packet.bitmask_hor = bitmask_hor;
    packet.vehicle_deg6_zoom = vehicle_deg6_zoom;
    packet.target_deg6_zoom = target_deg6_zoom;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_GAUSS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_GAUSS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_GAUSS_MIN_LEN, MAVLINK_MSG_ID_UAT_GAUSS_LEN, MAVLINK_MSG_ID_UAT_GAUSS_CRC);
}

/**
 * @brief Pack a uat_gauss message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param bitmask_hor  bit[0]:vehicle_pos  bit[1]:target_pos
 * @param vehicle_deg6_zoom  vehicle_deg6_zoom x
 * @param vehilce_x  projection x
 * @param vehilce_y  projection y 
 * @param target_deg6_zoom  target_deg6_zoom x
 * @param target_x  projection x
 * @param target_y  projection y 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_gauss_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t bitmask_hor,int8_t vehicle_deg6_zoom,int32_t vehilce_x,int32_t vehilce_y,int8_t target_deg6_zoom,int32_t target_x,int32_t target_y)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_GAUSS_LEN];
    _mav_put_int32_t(buf, 0, vehilce_x);
    _mav_put_int32_t(buf, 4, vehilce_y);
    _mav_put_int32_t(buf, 8, target_x);
    _mav_put_int32_t(buf, 12, target_y);
    _mav_put_uint8_t(buf, 16, bitmask_hor);
    _mav_put_int8_t(buf, 17, vehicle_deg6_zoom);
    _mav_put_int8_t(buf, 18, target_deg6_zoom);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_GAUSS_LEN);
#else
    mavlink_uat_gauss_t packet;
    packet.vehilce_x = vehilce_x;
    packet.vehilce_y = vehilce_y;
    packet.target_x = target_x;
    packet.target_y = target_y;
    packet.bitmask_hor = bitmask_hor;
    packet.vehicle_deg6_zoom = vehicle_deg6_zoom;
    packet.target_deg6_zoom = target_deg6_zoom;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_GAUSS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_GAUSS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_GAUSS_MIN_LEN, MAVLINK_MSG_ID_UAT_GAUSS_LEN, MAVLINK_MSG_ID_UAT_GAUSS_CRC);
}

/**
 * @brief Encode a uat_gauss struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_gauss C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_gauss_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_gauss_t* uat_gauss)
{
    return mavlink_msg_uat_gauss_pack(system_id, component_id, msg, uat_gauss->bitmask_hor, uat_gauss->vehicle_deg6_zoom, uat_gauss->vehilce_x, uat_gauss->vehilce_y, uat_gauss->target_deg6_zoom, uat_gauss->target_x, uat_gauss->target_y);
}

/**
 * @brief Encode a uat_gauss struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_gauss C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_gauss_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_gauss_t* uat_gauss)
{
    return mavlink_msg_uat_gauss_pack_chan(system_id, component_id, chan, msg, uat_gauss->bitmask_hor, uat_gauss->vehicle_deg6_zoom, uat_gauss->vehilce_x, uat_gauss->vehilce_y, uat_gauss->target_deg6_zoom, uat_gauss->target_x, uat_gauss->target_y);
}

/**
 * @brief Send a uat_gauss message
 * @param chan MAVLink channel to send the message
 *
 * @param bitmask_hor  bit[0]:vehicle_pos  bit[1]:target_pos
 * @param vehicle_deg6_zoom  vehicle_deg6_zoom x
 * @param vehilce_x  projection x
 * @param vehilce_y  projection y 
 * @param target_deg6_zoom  target_deg6_zoom x
 * @param target_x  projection x
 * @param target_y  projection y 
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_gauss_send(mavlink_channel_t chan, uint8_t bitmask_hor, int8_t vehicle_deg6_zoom, int32_t vehilce_x, int32_t vehilce_y, int8_t target_deg6_zoom, int32_t target_x, int32_t target_y)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_GAUSS_LEN];
    _mav_put_int32_t(buf, 0, vehilce_x);
    _mav_put_int32_t(buf, 4, vehilce_y);
    _mav_put_int32_t(buf, 8, target_x);
    _mav_put_int32_t(buf, 12, target_y);
    _mav_put_uint8_t(buf, 16, bitmask_hor);
    _mav_put_int8_t(buf, 17, vehicle_deg6_zoom);
    _mav_put_int8_t(buf, 18, target_deg6_zoom);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_GAUSS, buf, MAVLINK_MSG_ID_UAT_GAUSS_MIN_LEN, MAVLINK_MSG_ID_UAT_GAUSS_LEN, MAVLINK_MSG_ID_UAT_GAUSS_CRC);
#else
    mavlink_uat_gauss_t packet;
    packet.vehilce_x = vehilce_x;
    packet.vehilce_y = vehilce_y;
    packet.target_x = target_x;
    packet.target_y = target_y;
    packet.bitmask_hor = bitmask_hor;
    packet.vehicle_deg6_zoom = vehicle_deg6_zoom;
    packet.target_deg6_zoom = target_deg6_zoom;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_GAUSS, (const char *)&packet, MAVLINK_MSG_ID_UAT_GAUSS_MIN_LEN, MAVLINK_MSG_ID_UAT_GAUSS_LEN, MAVLINK_MSG_ID_UAT_GAUSS_CRC);
#endif
}

/**
 * @brief Send a uat_gauss message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_gauss_send_struct(mavlink_channel_t chan, const mavlink_uat_gauss_t* uat_gauss)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_gauss_send(chan, uat_gauss->bitmask_hor, uat_gauss->vehicle_deg6_zoom, uat_gauss->vehilce_x, uat_gauss->vehilce_y, uat_gauss->target_deg6_zoom, uat_gauss->target_x, uat_gauss->target_y);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_GAUSS, (const char *)uat_gauss, MAVLINK_MSG_ID_UAT_GAUSS_MIN_LEN, MAVLINK_MSG_ID_UAT_GAUSS_LEN, MAVLINK_MSG_ID_UAT_GAUSS_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_GAUSS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_gauss_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t bitmask_hor, int8_t vehicle_deg6_zoom, int32_t vehilce_x, int32_t vehilce_y, int8_t target_deg6_zoom, int32_t target_x, int32_t target_y)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_int32_t(buf, 0, vehilce_x);
    _mav_put_int32_t(buf, 4, vehilce_y);
    _mav_put_int32_t(buf, 8, target_x);
    _mav_put_int32_t(buf, 12, target_y);
    _mav_put_uint8_t(buf, 16, bitmask_hor);
    _mav_put_int8_t(buf, 17, vehicle_deg6_zoom);
    _mav_put_int8_t(buf, 18, target_deg6_zoom);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_GAUSS, buf, MAVLINK_MSG_ID_UAT_GAUSS_MIN_LEN, MAVLINK_MSG_ID_UAT_GAUSS_LEN, MAVLINK_MSG_ID_UAT_GAUSS_CRC);
#else
    mavlink_uat_gauss_t *packet = (mavlink_uat_gauss_t *)msgbuf;
    packet->vehilce_x = vehilce_x;
    packet->vehilce_y = vehilce_y;
    packet->target_x = target_x;
    packet->target_y = target_y;
    packet->bitmask_hor = bitmask_hor;
    packet->vehicle_deg6_zoom = vehicle_deg6_zoom;
    packet->target_deg6_zoom = target_deg6_zoom;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_GAUSS, (const char *)packet, MAVLINK_MSG_ID_UAT_GAUSS_MIN_LEN, MAVLINK_MSG_ID_UAT_GAUSS_LEN, MAVLINK_MSG_ID_UAT_GAUSS_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_GAUSS UNPACKING


/**
 * @brief Get field bitmask_hor from uat_gauss message
 *
 * @return  bit[0]:vehicle_pos  bit[1]:target_pos
 */
static inline uint8_t mavlink_msg_uat_gauss_get_bitmask_hor(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  16);
}

/**
 * @brief Get field vehicle_deg6_zoom from uat_gauss message
 *
 * @return  vehicle_deg6_zoom x
 */
static inline int8_t mavlink_msg_uat_gauss_get_vehicle_deg6_zoom(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int8_t(msg,  17);
}

/**
 * @brief Get field vehilce_x from uat_gauss message
 *
 * @return  projection x
 */
static inline int32_t mavlink_msg_uat_gauss_get_vehilce_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  0);
}

/**
 * @brief Get field vehilce_y from uat_gauss message
 *
 * @return  projection y 
 */
static inline int32_t mavlink_msg_uat_gauss_get_vehilce_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  4);
}

/**
 * @brief Get field target_deg6_zoom from uat_gauss message
 *
 * @return  target_deg6_zoom x
 */
static inline int8_t mavlink_msg_uat_gauss_get_target_deg6_zoom(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int8_t(msg,  18);
}

/**
 * @brief Get field target_x from uat_gauss message
 *
 * @return  projection x
 */
static inline int32_t mavlink_msg_uat_gauss_get_target_x(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  8);
}

/**
 * @brief Get field target_y from uat_gauss message
 *
 * @return  projection y 
 */
static inline int32_t mavlink_msg_uat_gauss_get_target_y(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  12);
}

/**
 * @brief Decode a uat_gauss message into a struct
 *
 * @param msg The message to decode
 * @param uat_gauss C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_gauss_decode(const mavlink_message_t* msg, mavlink_uat_gauss_t* uat_gauss)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_gauss->vehilce_x = mavlink_msg_uat_gauss_get_vehilce_x(msg);
    uat_gauss->vehilce_y = mavlink_msg_uat_gauss_get_vehilce_y(msg);
    uat_gauss->target_x = mavlink_msg_uat_gauss_get_target_x(msg);
    uat_gauss->target_y = mavlink_msg_uat_gauss_get_target_y(msg);
    uat_gauss->bitmask_hor = mavlink_msg_uat_gauss_get_bitmask_hor(msg);
    uat_gauss->vehicle_deg6_zoom = mavlink_msg_uat_gauss_get_vehicle_deg6_zoom(msg);
    uat_gauss->target_deg6_zoom = mavlink_msg_uat_gauss_get_target_deg6_zoom(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_GAUSS_LEN? msg->len : MAVLINK_MSG_ID_UAT_GAUSS_LEN;
        memset(uat_gauss, 0, MAVLINK_MSG_ID_UAT_GAUSS_LEN);
    memcpy(uat_gauss, _MAV_PAYLOAD(msg), len);
#endif
}
