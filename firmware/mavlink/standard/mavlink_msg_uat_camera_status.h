#pragma once
// MESSAGE UAT_CAMERA_STATUS PACKING

#define MAVLINK_MSG_ID_UAT_CAMERA_STATUS 193


typedef struct __mavlink_uat_camera_status_t {
 int32_t target_lon_deg_1e7; /*<  */
 int32_t target_lat_deg_1e7; /*<  */
 uint16_t visible_zoom; /*<  visible zoom number * 10 */
 uint16_t ir_zoom; /*<  ir zoom number * 10 */
 uint16_t laser_distance; /*<  distance unit:m */
 uint8_t visible_state; /*<  bit[0]:output enable/disable */
 uint8_t ir_state; /*<  bit[0]:output enable/disable bit[1:7]:enum IR_PALETTES*/
 uint8_t laser_state; /*<  bit[0]:output enable/disable */
 uint8_t camera_state; /*<  bit[0]:recording bit[1:3] stream_type */
} mavlink_uat_camera_status_t;

#define MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN 18
#define MAVLINK_MSG_ID_UAT_CAMERA_STATUS_MIN_LEN 18
#define MAVLINK_MSG_ID_193_LEN 18
#define MAVLINK_MSG_ID_193_MIN_LEN 18

#define MAVLINK_MSG_ID_UAT_CAMERA_STATUS_CRC 52
#define MAVLINK_MSG_ID_193_CRC 52



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_CAMERA_STATUS { \
    193, \
    "UAT_CAMERA_STATUS", \
    9, \
    {  { "visible_state", NULL, MAVLINK_TYPE_UINT8_T, 0, 14, offsetof(mavlink_uat_camera_status_t, visible_state) }, \
         { "ir_state", NULL, MAVLINK_TYPE_UINT8_T, 0, 15, offsetof(mavlink_uat_camera_status_t, ir_state) }, \
         { "laser_state", NULL, MAVLINK_TYPE_UINT8_T, 0, 16, offsetof(mavlink_uat_camera_status_t, laser_state) }, \
         { "visible_zoom", NULL, MAVLINK_TYPE_UINT16_T, 0, 8, offsetof(mavlink_uat_camera_status_t, visible_zoom) }, \
         { "ir_zoom", NULL, MAVLINK_TYPE_UINT16_T, 0, 10, offsetof(mavlink_uat_camera_status_t, ir_zoom) }, \
         { "laser_distance", NULL, MAVLINK_TYPE_UINT16_T, 0, 12, offsetof(mavlink_uat_camera_status_t, laser_distance) }, \
         { "camera_state", NULL, MAVLINK_TYPE_UINT8_T, 0, 17, offsetof(mavlink_uat_camera_status_t, camera_state) }, \
         { "target_lon_deg_1e7", NULL, MAVLINK_TYPE_INT32_T, 0, 0, offsetof(mavlink_uat_camera_status_t, target_lon_deg_1e7) }, \
         { "target_lat_deg_1e7", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_uat_camera_status_t, target_lat_deg_1e7) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_CAMERA_STATUS { \
    "UAT_CAMERA_STATUS", \
    9, \
    {  { "visible_state", NULL, MAVLINK_TYPE_UINT8_T, 0, 14, offsetof(mavlink_uat_camera_status_t, visible_state) }, \
         { "ir_state", NULL, MAVLINK_TYPE_UINT8_T, 0, 15, offsetof(mavlink_uat_camera_status_t, ir_state) }, \
         { "laser_state", NULL, MAVLINK_TYPE_UINT8_T, 0, 16, offsetof(mavlink_uat_camera_status_t, laser_state) }, \
         { "visible_zoom", NULL, MAVLINK_TYPE_UINT16_T, 0, 8, offsetof(mavlink_uat_camera_status_t, visible_zoom) }, \
         { "ir_zoom", NULL, MAVLINK_TYPE_UINT16_T, 0, 10, offsetof(mavlink_uat_camera_status_t, ir_zoom) }, \
         { "laser_distance", NULL, MAVLINK_TYPE_UINT16_T, 0, 12, offsetof(mavlink_uat_camera_status_t, laser_distance) }, \
         { "camera_state", NULL, MAVLINK_TYPE_UINT8_T, 0, 17, offsetof(mavlink_uat_camera_status_t, camera_state) }, \
         { "target_lon_deg_1e7", NULL, MAVLINK_TYPE_INT32_T, 0, 0, offsetof(mavlink_uat_camera_status_t, target_lon_deg_1e7) }, \
         { "target_lat_deg_1e7", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_uat_camera_status_t, target_lat_deg_1e7) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_camera_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param visible_state  bit[0]:output enable/disable 
 * @param ir_state  bit[0]:output enable/disable bit[1:7]:enum IR_PALETTES
 * @param laser_state  bit[0]:output enable/disable 
 * @param visible_zoom  visible zoom number * 10 
 * @param ir_zoom  ir zoom number * 10 
 * @param laser_distance  distance unit:m 
 * @param camera_state  bit[0]:recording bit[1:3] stream_type 
 * @param target_lon_deg_1e7  
 * @param target_lat_deg_1e7  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_camera_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint8_t visible_state, uint8_t ir_state, uint8_t laser_state, uint16_t visible_zoom, uint16_t ir_zoom, uint16_t laser_distance, uint8_t camera_state, int32_t target_lon_deg_1e7, int32_t target_lat_deg_1e7)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN];
    _mav_put_int32_t(buf, 0, target_lon_deg_1e7);
    _mav_put_int32_t(buf, 4, target_lat_deg_1e7);
    _mav_put_uint16_t(buf, 8, visible_zoom);
    _mav_put_uint16_t(buf, 10, ir_zoom);
    _mav_put_uint16_t(buf, 12, laser_distance);
    _mav_put_uint8_t(buf, 14, visible_state);
    _mav_put_uint8_t(buf, 15, ir_state);
    _mav_put_uint8_t(buf, 16, laser_state);
    _mav_put_uint8_t(buf, 17, camera_state);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN);
#else
    mavlink_uat_camera_status_t packet;
    packet.target_lon_deg_1e7 = target_lon_deg_1e7;
    packet.target_lat_deg_1e7 = target_lat_deg_1e7;
    packet.visible_zoom = visible_zoom;
    packet.ir_zoom = ir_zoom;
    packet.laser_distance = laser_distance;
    packet.visible_state = visible_state;
    packet.ir_state = ir_state;
    packet.laser_state = laser_state;
    packet.camera_state = camera_state;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_CAMERA_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_CRC);
}

/**
 * @brief Pack a uat_camera_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param visible_state  bit[0]:output enable/disable 
 * @param ir_state  bit[0]:output enable/disable bit[1:7]:enum IR_PALETTES
 * @param laser_state  bit[0]:output enable/disable 
 * @param visible_zoom  visible zoom number * 10 
 * @param ir_zoom  ir zoom number * 10 
 * @param laser_distance  distance unit:m 
 * @param camera_state  bit[0]:recording bit[1:3] stream_type 
 * @param target_lon_deg_1e7  
 * @param target_lat_deg_1e7  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_camera_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint8_t visible_state,uint8_t ir_state,uint8_t laser_state,uint16_t visible_zoom,uint16_t ir_zoom,uint16_t laser_distance,uint8_t camera_state,int32_t target_lon_deg_1e7,int32_t target_lat_deg_1e7)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN];
    _mav_put_int32_t(buf, 0, target_lon_deg_1e7);
    _mav_put_int32_t(buf, 4, target_lat_deg_1e7);
    _mav_put_uint16_t(buf, 8, visible_zoom);
    _mav_put_uint16_t(buf, 10, ir_zoom);
    _mav_put_uint16_t(buf, 12, laser_distance);
    _mav_put_uint8_t(buf, 14, visible_state);
    _mav_put_uint8_t(buf, 15, ir_state);
    _mav_put_uint8_t(buf, 16, laser_state);
    _mav_put_uint8_t(buf, 17, camera_state);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN);
#else
    mavlink_uat_camera_status_t packet;
    packet.target_lon_deg_1e7 = target_lon_deg_1e7;
    packet.target_lat_deg_1e7 = target_lat_deg_1e7;
    packet.visible_zoom = visible_zoom;
    packet.ir_zoom = ir_zoom;
    packet.laser_distance = laser_distance;
    packet.visible_state = visible_state;
    packet.ir_state = ir_state;
    packet.laser_state = laser_state;
    packet.camera_state = camera_state;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_CAMERA_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_CRC);
}

/**
 * @brief Encode a uat_camera_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_camera_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_camera_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_camera_status_t* uat_camera_status)
{
    return mavlink_msg_uat_camera_status_pack(system_id, component_id, msg, uat_camera_status->visible_state, uat_camera_status->ir_state, uat_camera_status->laser_state, uat_camera_status->visible_zoom, uat_camera_status->ir_zoom, uat_camera_status->laser_distance, uat_camera_status->camera_state, uat_camera_status->target_lon_deg_1e7, uat_camera_status->target_lat_deg_1e7);
}

/**
 * @brief Encode a uat_camera_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_camera_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_camera_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_camera_status_t* uat_camera_status)
{
    return mavlink_msg_uat_camera_status_pack_chan(system_id, component_id, chan, msg, uat_camera_status->visible_state, uat_camera_status->ir_state, uat_camera_status->laser_state, uat_camera_status->visible_zoom, uat_camera_status->ir_zoom, uat_camera_status->laser_distance, uat_camera_status->camera_state, uat_camera_status->target_lon_deg_1e7, uat_camera_status->target_lat_deg_1e7);
}

/**
 * @brief Send a uat_camera_status message
 * @param chan MAVLink channel to send the message
 *
 * @param visible_state  bit[0]:output enable/disable 
 * @param ir_state  bit[0]:output enable/disable bit[1:7]:enum IR_PALETTES
 * @param laser_state  bit[0]:output enable/disable 
 * @param visible_zoom  visible zoom number * 10 
 * @param ir_zoom  ir zoom number * 10 
 * @param laser_distance  distance unit:m 
 * @param camera_state  bit[0]:recording bit[1:3] stream_type 
 * @param target_lon_deg_1e7  
 * @param target_lat_deg_1e7  
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_camera_status_send(mavlink_channel_t chan, uint8_t visible_state, uint8_t ir_state, uint8_t laser_state, uint16_t visible_zoom, uint16_t ir_zoom, uint16_t laser_distance, uint8_t camera_state, int32_t target_lon_deg_1e7, int32_t target_lat_deg_1e7)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN];
    _mav_put_int32_t(buf, 0, target_lon_deg_1e7);
    _mav_put_int32_t(buf, 4, target_lat_deg_1e7);
    _mav_put_uint16_t(buf, 8, visible_zoom);
    _mav_put_uint16_t(buf, 10, ir_zoom);
    _mav_put_uint16_t(buf, 12, laser_distance);
    _mav_put_uint8_t(buf, 14, visible_state);
    _mav_put_uint8_t(buf, 15, ir_state);
    _mav_put_uint8_t(buf, 16, laser_state);
    _mav_put_uint8_t(buf, 17, camera_state);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_CAMERA_STATUS, buf, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_CRC);
#else
    mavlink_uat_camera_status_t packet;
    packet.target_lon_deg_1e7 = target_lon_deg_1e7;
    packet.target_lat_deg_1e7 = target_lat_deg_1e7;
    packet.visible_zoom = visible_zoom;
    packet.ir_zoom = ir_zoom;
    packet.laser_distance = laser_distance;
    packet.visible_state = visible_state;
    packet.ir_state = ir_state;
    packet.laser_state = laser_state;
    packet.camera_state = camera_state;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_CAMERA_STATUS, (const char *)&packet, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_CRC);
#endif
}

/**
 * @brief Send a uat_camera_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_camera_status_send_struct(mavlink_channel_t chan, const mavlink_uat_camera_status_t* uat_camera_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_camera_status_send(chan, uat_camera_status->visible_state, uat_camera_status->ir_state, uat_camera_status->laser_state, uat_camera_status->visible_zoom, uat_camera_status->ir_zoom, uat_camera_status->laser_distance, uat_camera_status->camera_state, uat_camera_status->target_lon_deg_1e7, uat_camera_status->target_lat_deg_1e7);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_CAMERA_STATUS, (const char *)uat_camera_status, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_camera_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint8_t visible_state, uint8_t ir_state, uint8_t laser_state, uint16_t visible_zoom, uint16_t ir_zoom, uint16_t laser_distance, uint8_t camera_state, int32_t target_lon_deg_1e7, int32_t target_lat_deg_1e7)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_int32_t(buf, 0, target_lon_deg_1e7);
    _mav_put_int32_t(buf, 4, target_lat_deg_1e7);
    _mav_put_uint16_t(buf, 8, visible_zoom);
    _mav_put_uint16_t(buf, 10, ir_zoom);
    _mav_put_uint16_t(buf, 12, laser_distance);
    _mav_put_uint8_t(buf, 14, visible_state);
    _mav_put_uint8_t(buf, 15, ir_state);
    _mav_put_uint8_t(buf, 16, laser_state);
    _mav_put_uint8_t(buf, 17, camera_state);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_CAMERA_STATUS, buf, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_CRC);
#else
    mavlink_uat_camera_status_t *packet = (mavlink_uat_camera_status_t *)msgbuf;
    packet->target_lon_deg_1e7 = target_lon_deg_1e7;
    packet->target_lat_deg_1e7 = target_lat_deg_1e7;
    packet->visible_zoom = visible_zoom;
    packet->ir_zoom = ir_zoom;
    packet->laser_distance = laser_distance;
    packet->visible_state = visible_state;
    packet->ir_state = ir_state;
    packet->laser_state = laser_state;
    packet->camera_state = camera_state;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_CAMERA_STATUS, (const char *)packet, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_CAMERA_STATUS UNPACKING


/**
 * @brief Get field visible_state from uat_camera_status message
 *
 * @return  bit[0]:output enable/disable 
 */
static inline uint8_t mavlink_msg_uat_camera_status_get_visible_state(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  14);
}

/**
 * @brief Get field ir_state from uat_camera_status message
 *
 * @return  bit[0]:output enable/disable bit[1:7]:enum IR_PALETTES
 */
static inline uint8_t mavlink_msg_uat_camera_status_get_ir_state(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  15);
}

/**
 * @brief Get field laser_state from uat_camera_status message
 *
 * @return  bit[0]:output enable/disable 
 */
static inline uint8_t mavlink_msg_uat_camera_status_get_laser_state(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  16);
}

/**
 * @brief Get field visible_zoom from uat_camera_status message
 *
 * @return  visible zoom number * 10 
 */
static inline uint16_t mavlink_msg_uat_camera_status_get_visible_zoom(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  8);
}

/**
 * @brief Get field ir_zoom from uat_camera_status message
 *
 * @return  ir zoom number * 10 
 */
static inline uint16_t mavlink_msg_uat_camera_status_get_ir_zoom(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  10);
}

/**
 * @brief Get field laser_distance from uat_camera_status message
 *
 * @return  distance unit:m 
 */
static inline uint16_t mavlink_msg_uat_camera_status_get_laser_distance(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  12);
}

/**
 * @brief Get field camera_state from uat_camera_status message
 *
 * @return  bit[0]:recording bit[1:3] stream_type 
 */
static inline uint8_t mavlink_msg_uat_camera_status_get_camera_state(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  17);
}

/**
 * @brief Get field target_lon_deg_1e7 from uat_camera_status message
 *
 * @return  
 */
static inline int32_t mavlink_msg_uat_camera_status_get_target_lon_deg_1e7(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  0);
}

/**
 * @brief Get field target_lat_deg_1e7 from uat_camera_status message
 *
 * @return  
 */
static inline int32_t mavlink_msg_uat_camera_status_get_target_lat_deg_1e7(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  4);
}

/**
 * @brief Decode a uat_camera_status message into a struct
 *
 * @param msg The message to decode
 * @param uat_camera_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_camera_status_decode(const mavlink_message_t* msg, mavlink_uat_camera_status_t* uat_camera_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_camera_status->target_lon_deg_1e7 = mavlink_msg_uat_camera_status_get_target_lon_deg_1e7(msg);
    uat_camera_status->target_lat_deg_1e7 = mavlink_msg_uat_camera_status_get_target_lat_deg_1e7(msg);
    uat_camera_status->visible_zoom = mavlink_msg_uat_camera_status_get_visible_zoom(msg);
    uat_camera_status->ir_zoom = mavlink_msg_uat_camera_status_get_ir_zoom(msg);
    uat_camera_status->laser_distance = mavlink_msg_uat_camera_status_get_laser_distance(msg);
    uat_camera_status->visible_state = mavlink_msg_uat_camera_status_get_visible_state(msg);
    uat_camera_status->ir_state = mavlink_msg_uat_camera_status_get_ir_state(msg);
    uat_camera_status->laser_state = mavlink_msg_uat_camera_status_get_laser_state(msg);
    uat_camera_status->camera_state = mavlink_msg_uat_camera_status_get_camera_state(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN? msg->len : MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN;
        memset(uat_camera_status, 0, MAVLINK_MSG_ID_UAT_CAMERA_STATUS_LEN);
    memcpy(uat_camera_status, _MAV_PAYLOAD(msg), len);
#endif
}
