#pragma once
// MESSAGE UAT_TRACK_STATUS PACKING

#define MAVLINK_MSG_ID_UAT_TRACK_STATUS 186


typedef struct __mavlink_uat_track_status_t {
 uint32_t device_id; /*<  payload id*/
 float rec_confidence; /*<  */
 float rectangle_x1; /*<  empty */
 float rectangle_y1; /*<  empty */
 float rectangle_x2; /*<  empty */
 float rectangle_y2; /*<  empty */
 int32_t latitude; /*<  latitude in degrees * 10^7 */
 int32_t longitude; /*<  longitude in degrees * 10^7 */
 int16_t alt; /*<  alt meter * 10^2*/
 uint8_t target_id; /*<  */
 uint8_t track_state; /*<   enum AITRACK_STATE */
 uint8_t track_source; /*<   enum AITRACK_SOURCE */
 uint8_t rec_type; /*<  */
} mavlink_uat_track_status_t;

#define MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN 38
#define MAVLINK_MSG_ID_UAT_TRACK_STATUS_MIN_LEN 38
#define MAVLINK_MSG_ID_186_LEN 38
#define MAVLINK_MSG_ID_186_MIN_LEN 38

#define MAVLINK_MSG_ID_UAT_TRACK_STATUS_CRC 235
#define MAVLINK_MSG_ID_186_CRC 235



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_TRACK_STATUS { \
    186, \
    "UAT_TRACK_STATUS", \
    13, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_track_status_t, device_id) }, \
         { "target_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 34, offsetof(mavlink_uat_track_status_t, target_id) }, \
         { "track_state", NULL, MAVLINK_TYPE_UINT8_T, 0, 35, offsetof(mavlink_uat_track_status_t, track_state) }, \
         { "track_source", NULL, MAVLINK_TYPE_UINT8_T, 0, 36, offsetof(mavlink_uat_track_status_t, track_source) }, \
         { "rec_type", NULL, MAVLINK_TYPE_UINT8_T, 0, 37, offsetof(mavlink_uat_track_status_t, rec_type) }, \
         { "rec_confidence", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_uat_track_status_t, rec_confidence) }, \
         { "rectangle_x1", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_uat_track_status_t, rectangle_x1) }, \
         { "rectangle_y1", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_uat_track_status_t, rectangle_y1) }, \
         { "rectangle_x2", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_uat_track_status_t, rectangle_x2) }, \
         { "rectangle_y2", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_uat_track_status_t, rectangle_y2) }, \
         { "latitude", NULL, MAVLINK_TYPE_INT32_T, 0, 24, offsetof(mavlink_uat_track_status_t, latitude) }, \
         { "longitude", NULL, MAVLINK_TYPE_INT32_T, 0, 28, offsetof(mavlink_uat_track_status_t, longitude) }, \
         { "alt", NULL, MAVLINK_TYPE_INT16_T, 0, 32, offsetof(mavlink_uat_track_status_t, alt) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_TRACK_STATUS { \
    "UAT_TRACK_STATUS", \
    13, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_track_status_t, device_id) }, \
         { "target_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 34, offsetof(mavlink_uat_track_status_t, target_id) }, \
         { "track_state", NULL, MAVLINK_TYPE_UINT8_T, 0, 35, offsetof(mavlink_uat_track_status_t, track_state) }, \
         { "track_source", NULL, MAVLINK_TYPE_UINT8_T, 0, 36, offsetof(mavlink_uat_track_status_t, track_source) }, \
         { "rec_type", NULL, MAVLINK_TYPE_UINT8_T, 0, 37, offsetof(mavlink_uat_track_status_t, rec_type) }, \
         { "rec_confidence", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_uat_track_status_t, rec_confidence) }, \
         { "rectangle_x1", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_uat_track_status_t, rectangle_x1) }, \
         { "rectangle_y1", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_uat_track_status_t, rectangle_y1) }, \
         { "rectangle_x2", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_uat_track_status_t, rectangle_x2) }, \
         { "rectangle_y2", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_uat_track_status_t, rectangle_y2) }, \
         { "latitude", NULL, MAVLINK_TYPE_INT32_T, 0, 24, offsetof(mavlink_uat_track_status_t, latitude) }, \
         { "longitude", NULL, MAVLINK_TYPE_INT32_T, 0, 28, offsetof(mavlink_uat_track_status_t, longitude) }, \
         { "alt", NULL, MAVLINK_TYPE_INT16_T, 0, 32, offsetof(mavlink_uat_track_status_t, alt) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_track_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param device_id  payload id
 * @param target_id  
 * @param track_state   enum AITRACK_STATE 
 * @param track_source   enum AITRACK_SOURCE 
 * @param rec_type  
 * @param rec_confidence  
 * @param rectangle_x1  empty 
 * @param rectangle_y1  empty 
 * @param rectangle_x2  empty 
 * @param rectangle_y2  empty 
 * @param latitude  latitude in degrees * 10^7 
 * @param longitude  longitude in degrees * 10^7 
 * @param alt  alt meter * 10^2
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_track_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t device_id, uint8_t target_id, uint8_t track_state, uint8_t track_source, uint8_t rec_type, float rec_confidence, float rectangle_x1, float rectangle_y1, float rectangle_x2, float rectangle_y2, int32_t latitude, int32_t longitude, int16_t alt)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_float(buf, 4, rec_confidence);
    _mav_put_float(buf, 8, rectangle_x1);
    _mav_put_float(buf, 12, rectangle_y1);
    _mav_put_float(buf, 16, rectangle_x2);
    _mav_put_float(buf, 20, rectangle_y2);
    _mav_put_int32_t(buf, 24, latitude);
    _mav_put_int32_t(buf, 28, longitude);
    _mav_put_int16_t(buf, 32, alt);
    _mav_put_uint8_t(buf, 34, target_id);
    _mav_put_uint8_t(buf, 35, track_state);
    _mav_put_uint8_t(buf, 36, track_source);
    _mav_put_uint8_t(buf, 37, rec_type);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN);
#else
    mavlink_uat_track_status_t packet;
    packet.device_id = device_id;
    packet.rec_confidence = rec_confidence;
    packet.rectangle_x1 = rectangle_x1;
    packet.rectangle_y1 = rectangle_y1;
    packet.rectangle_x2 = rectangle_x2;
    packet.rectangle_y2 = rectangle_y2;
    packet.latitude = latitude;
    packet.longitude = longitude;
    packet.alt = alt;
    packet.target_id = target_id;
    packet.track_state = track_state;
    packet.track_source = track_source;
    packet.rec_type = rec_type;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_TRACK_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_TRACK_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_CRC);
}

/**
 * @brief Pack a uat_track_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param device_id  payload id
 * @param target_id  
 * @param track_state   enum AITRACK_STATE 
 * @param track_source   enum AITRACK_SOURCE 
 * @param rec_type  
 * @param rec_confidence  
 * @param rectangle_x1  empty 
 * @param rectangle_y1  empty 
 * @param rectangle_x2  empty 
 * @param rectangle_y2  empty 
 * @param latitude  latitude in degrees * 10^7 
 * @param longitude  longitude in degrees * 10^7 
 * @param alt  alt meter * 10^2
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_track_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t device_id,uint8_t target_id,uint8_t track_state,uint8_t track_source,uint8_t rec_type,float rec_confidence,float rectangle_x1,float rectangle_y1,float rectangle_x2,float rectangle_y2,int32_t latitude,int32_t longitude,int16_t alt)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_float(buf, 4, rec_confidence);
    _mav_put_float(buf, 8, rectangle_x1);
    _mav_put_float(buf, 12, rectangle_y1);
    _mav_put_float(buf, 16, rectangle_x2);
    _mav_put_float(buf, 20, rectangle_y2);
    _mav_put_int32_t(buf, 24, latitude);
    _mav_put_int32_t(buf, 28, longitude);
    _mav_put_int16_t(buf, 32, alt);
    _mav_put_uint8_t(buf, 34, target_id);
    _mav_put_uint8_t(buf, 35, track_state);
    _mav_put_uint8_t(buf, 36, track_source);
    _mav_put_uint8_t(buf, 37, rec_type);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN);
#else
    mavlink_uat_track_status_t packet;
    packet.device_id = device_id;
    packet.rec_confidence = rec_confidence;
    packet.rectangle_x1 = rectangle_x1;
    packet.rectangle_y1 = rectangle_y1;
    packet.rectangle_x2 = rectangle_x2;
    packet.rectangle_y2 = rectangle_y2;
    packet.latitude = latitude;
    packet.longitude = longitude;
    packet.alt = alt;
    packet.target_id = target_id;
    packet.track_state = track_state;
    packet.track_source = track_source;
    packet.rec_type = rec_type;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_TRACK_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_TRACK_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_CRC);
}

/**
 * @brief Encode a uat_track_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_track_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_track_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_track_status_t* uat_track_status)
{
    return mavlink_msg_uat_track_status_pack(system_id, component_id, msg, uat_track_status->device_id, uat_track_status->target_id, uat_track_status->track_state, uat_track_status->track_source, uat_track_status->rec_type, uat_track_status->rec_confidence, uat_track_status->rectangle_x1, uat_track_status->rectangle_y1, uat_track_status->rectangle_x2, uat_track_status->rectangle_y2, uat_track_status->latitude, uat_track_status->longitude, uat_track_status->alt);
}

/**
 * @brief Encode a uat_track_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_track_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_track_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_track_status_t* uat_track_status)
{
    return mavlink_msg_uat_track_status_pack_chan(system_id, component_id, chan, msg, uat_track_status->device_id, uat_track_status->target_id, uat_track_status->track_state, uat_track_status->track_source, uat_track_status->rec_type, uat_track_status->rec_confidence, uat_track_status->rectangle_x1, uat_track_status->rectangle_y1, uat_track_status->rectangle_x2, uat_track_status->rectangle_y2, uat_track_status->latitude, uat_track_status->longitude, uat_track_status->alt);
}

/**
 * @brief Send a uat_track_status message
 * @param chan MAVLink channel to send the message
 *
 * @param device_id  payload id
 * @param target_id  
 * @param track_state   enum AITRACK_STATE 
 * @param track_source   enum AITRACK_SOURCE 
 * @param rec_type  
 * @param rec_confidence  
 * @param rectangle_x1  empty 
 * @param rectangle_y1  empty 
 * @param rectangle_x2  empty 
 * @param rectangle_y2  empty 
 * @param latitude  latitude in degrees * 10^7 
 * @param longitude  longitude in degrees * 10^7 
 * @param alt  alt meter * 10^2
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_track_status_send(mavlink_channel_t chan, uint32_t device_id, uint8_t target_id, uint8_t track_state, uint8_t track_source, uint8_t rec_type, float rec_confidence, float rectangle_x1, float rectangle_y1, float rectangle_x2, float rectangle_y2, int32_t latitude, int32_t longitude, int16_t alt)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_float(buf, 4, rec_confidence);
    _mav_put_float(buf, 8, rectangle_x1);
    _mav_put_float(buf, 12, rectangle_y1);
    _mav_put_float(buf, 16, rectangle_x2);
    _mav_put_float(buf, 20, rectangle_y2);
    _mav_put_int32_t(buf, 24, latitude);
    _mav_put_int32_t(buf, 28, longitude);
    _mav_put_int16_t(buf, 32, alt);
    _mav_put_uint8_t(buf, 34, target_id);
    _mav_put_uint8_t(buf, 35, track_state);
    _mav_put_uint8_t(buf, 36, track_source);
    _mav_put_uint8_t(buf, 37, rec_type);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_TRACK_STATUS, buf, MAVLINK_MSG_ID_UAT_TRACK_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_CRC);
#else
    mavlink_uat_track_status_t packet;
    packet.device_id = device_id;
    packet.rec_confidence = rec_confidence;
    packet.rectangle_x1 = rectangle_x1;
    packet.rectangle_y1 = rectangle_y1;
    packet.rectangle_x2 = rectangle_x2;
    packet.rectangle_y2 = rectangle_y2;
    packet.latitude = latitude;
    packet.longitude = longitude;
    packet.alt = alt;
    packet.target_id = target_id;
    packet.track_state = track_state;
    packet.track_source = track_source;
    packet.rec_type = rec_type;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_TRACK_STATUS, (const char *)&packet, MAVLINK_MSG_ID_UAT_TRACK_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_CRC);
#endif
}

/**
 * @brief Send a uat_track_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_track_status_send_struct(mavlink_channel_t chan, const mavlink_uat_track_status_t* uat_track_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_track_status_send(chan, uat_track_status->device_id, uat_track_status->target_id, uat_track_status->track_state, uat_track_status->track_source, uat_track_status->rec_type, uat_track_status->rec_confidence, uat_track_status->rectangle_x1, uat_track_status->rectangle_y1, uat_track_status->rectangle_x2, uat_track_status->rectangle_y2, uat_track_status->latitude, uat_track_status->longitude, uat_track_status->alt);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_TRACK_STATUS, (const char *)uat_track_status, MAVLINK_MSG_ID_UAT_TRACK_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_track_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t device_id, uint8_t target_id, uint8_t track_state, uint8_t track_source, uint8_t rec_type, float rec_confidence, float rectangle_x1, float rectangle_y1, float rectangle_x2, float rectangle_y2, int32_t latitude, int32_t longitude, int16_t alt)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_float(buf, 4, rec_confidence);
    _mav_put_float(buf, 8, rectangle_x1);
    _mav_put_float(buf, 12, rectangle_y1);
    _mav_put_float(buf, 16, rectangle_x2);
    _mav_put_float(buf, 20, rectangle_y2);
    _mav_put_int32_t(buf, 24, latitude);
    _mav_put_int32_t(buf, 28, longitude);
    _mav_put_int16_t(buf, 32, alt);
    _mav_put_uint8_t(buf, 34, target_id);
    _mav_put_uint8_t(buf, 35, track_state);
    _mav_put_uint8_t(buf, 36, track_source);
    _mav_put_uint8_t(buf, 37, rec_type);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_TRACK_STATUS, buf, MAVLINK_MSG_ID_UAT_TRACK_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_CRC);
#else
    mavlink_uat_track_status_t *packet = (mavlink_uat_track_status_t *)msgbuf;
    packet->device_id = device_id;
    packet->rec_confidence = rec_confidence;
    packet->rectangle_x1 = rectangle_x1;
    packet->rectangle_y1 = rectangle_y1;
    packet->rectangle_x2 = rectangle_x2;
    packet->rectangle_y2 = rectangle_y2;
    packet->latitude = latitude;
    packet->longitude = longitude;
    packet->alt = alt;
    packet->target_id = target_id;
    packet->track_state = track_state;
    packet->track_source = track_source;
    packet->rec_type = rec_type;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_TRACK_STATUS, (const char *)packet, MAVLINK_MSG_ID_UAT_TRACK_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN, MAVLINK_MSG_ID_UAT_TRACK_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_TRACK_STATUS UNPACKING


/**
 * @brief Get field device_id from uat_track_status message
 *
 * @return  payload id
 */
static inline uint32_t mavlink_msg_uat_track_status_get_device_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field target_id from uat_track_status message
 *
 * @return  
 */
static inline uint8_t mavlink_msg_uat_track_status_get_target_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  34);
}

/**
 * @brief Get field track_state from uat_track_status message
 *
 * @return   enum AITRACK_STATE 
 */
static inline uint8_t mavlink_msg_uat_track_status_get_track_state(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  35);
}

/**
 * @brief Get field track_source from uat_track_status message
 *
 * @return   enum AITRACK_SOURCE 
 */
static inline uint8_t mavlink_msg_uat_track_status_get_track_source(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  36);
}

/**
 * @brief Get field rec_type from uat_track_status message
 *
 * @return  
 */
static inline uint8_t mavlink_msg_uat_track_status_get_rec_type(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  37);
}

/**
 * @brief Get field rec_confidence from uat_track_status message
 *
 * @return  
 */
static inline float mavlink_msg_uat_track_status_get_rec_confidence(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field rectangle_x1 from uat_track_status message
 *
 * @return  empty 
 */
static inline float mavlink_msg_uat_track_status_get_rectangle_x1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field rectangle_y1 from uat_track_status message
 *
 * @return  empty 
 */
static inline float mavlink_msg_uat_track_status_get_rectangle_y1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field rectangle_x2 from uat_track_status message
 *
 * @return  empty 
 */
static inline float mavlink_msg_uat_track_status_get_rectangle_x2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field rectangle_y2 from uat_track_status message
 *
 * @return  empty 
 */
static inline float mavlink_msg_uat_track_status_get_rectangle_y2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field latitude from uat_track_status message
 *
 * @return  latitude in degrees * 10^7 
 */
static inline int32_t mavlink_msg_uat_track_status_get_latitude(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  24);
}

/**
 * @brief Get field longitude from uat_track_status message
 *
 * @return  longitude in degrees * 10^7 
 */
static inline int32_t mavlink_msg_uat_track_status_get_longitude(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  28);
}

/**
 * @brief Get field alt from uat_track_status message
 *
 * @return  alt meter * 10^2
 */
static inline int16_t mavlink_msg_uat_track_status_get_alt(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  32);
}

/**
 * @brief Decode a uat_track_status message into a struct
 *
 * @param msg The message to decode
 * @param uat_track_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_track_status_decode(const mavlink_message_t* msg, mavlink_uat_track_status_t* uat_track_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_track_status->device_id = mavlink_msg_uat_track_status_get_device_id(msg);
    uat_track_status->rec_confidence = mavlink_msg_uat_track_status_get_rec_confidence(msg);
    uat_track_status->rectangle_x1 = mavlink_msg_uat_track_status_get_rectangle_x1(msg);
    uat_track_status->rectangle_y1 = mavlink_msg_uat_track_status_get_rectangle_y1(msg);
    uat_track_status->rectangle_x2 = mavlink_msg_uat_track_status_get_rectangle_x2(msg);
    uat_track_status->rectangle_y2 = mavlink_msg_uat_track_status_get_rectangle_y2(msg);
    uat_track_status->latitude = mavlink_msg_uat_track_status_get_latitude(msg);
    uat_track_status->longitude = mavlink_msg_uat_track_status_get_longitude(msg);
    uat_track_status->alt = mavlink_msg_uat_track_status_get_alt(msg);
    uat_track_status->target_id = mavlink_msg_uat_track_status_get_target_id(msg);
    uat_track_status->track_state = mavlink_msg_uat_track_status_get_track_state(msg);
    uat_track_status->track_source = mavlink_msg_uat_track_status_get_track_source(msg);
    uat_track_status->rec_type = mavlink_msg_uat_track_status_get_rec_type(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN? msg->len : MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN;
        memset(uat_track_status, 0, MAVLINK_MSG_ID_UAT_TRACK_STATUS_LEN);
    memcpy(uat_track_status, _MAV_PAYLOAD(msg), len);
#endif
}
