#pragma once
// MESSAGE UAT_RECOGNIZE_STATUS PACKING

#define MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS 185


typedef struct __mavlink_uat_recognize_status_t {
 uint32_t device_id; /*<  payload id*/
 float rec_confidence; /*<  */
 float rectangle_x1; /*<  empty */
 float rectangle_y1; /*<  empty */
 float rectangle_x2; /*<  empty */
 float rectangle_y2; /*<  empty */
 uint8_t target_id; /*<  */
 uint8_t rec_type; /*<  */
} mavlink_uat_recognize_status_t;

#define MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN 26
#define MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_MIN_LEN 26
#define MAVLINK_MSG_ID_185_LEN 26
#define MAVLINK_MSG_ID_185_MIN_LEN 26

#define MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_CRC 38
#define MAVLINK_MSG_ID_185_CRC 38



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_RECOGNIZE_STATUS { \
    185, \
    "UAT_RECOGNIZE_STATUS", \
    8, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_recognize_status_t, device_id) }, \
         { "target_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 24, offsetof(mavlink_uat_recognize_status_t, target_id) }, \
         { "rec_type", NULL, MAVLINK_TYPE_UINT8_T, 0, 25, offsetof(mavlink_uat_recognize_status_t, rec_type) }, \
         { "rec_confidence", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_uat_recognize_status_t, rec_confidence) }, \
         { "rectangle_x1", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_uat_recognize_status_t, rectangle_x1) }, \
         { "rectangle_y1", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_uat_recognize_status_t, rectangle_y1) }, \
         { "rectangle_x2", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_uat_recognize_status_t, rectangle_x2) }, \
         { "rectangle_y2", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_uat_recognize_status_t, rectangle_y2) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_RECOGNIZE_STATUS { \
    "UAT_RECOGNIZE_STATUS", \
    8, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_recognize_status_t, device_id) }, \
         { "target_id", NULL, MAVLINK_TYPE_UINT8_T, 0, 24, offsetof(mavlink_uat_recognize_status_t, target_id) }, \
         { "rec_type", NULL, MAVLINK_TYPE_UINT8_T, 0, 25, offsetof(mavlink_uat_recognize_status_t, rec_type) }, \
         { "rec_confidence", NULL, MAVLINK_TYPE_FLOAT, 0, 4, offsetof(mavlink_uat_recognize_status_t, rec_confidence) }, \
         { "rectangle_x1", NULL, MAVLINK_TYPE_FLOAT, 0, 8, offsetof(mavlink_uat_recognize_status_t, rectangle_x1) }, \
         { "rectangle_y1", NULL, MAVLINK_TYPE_FLOAT, 0, 12, offsetof(mavlink_uat_recognize_status_t, rectangle_y1) }, \
         { "rectangle_x2", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_uat_recognize_status_t, rectangle_x2) }, \
         { "rectangle_y2", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_uat_recognize_status_t, rectangle_y2) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_recognize_status message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param device_id  payload id
 * @param target_id  
 * @param rec_type  
 * @param rec_confidence  
 * @param rectangle_x1  empty 
 * @param rectangle_y1  empty 
 * @param rectangle_x2  empty 
 * @param rectangle_y2  empty 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_recognize_status_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t device_id, uint8_t target_id, uint8_t rec_type, float rec_confidence, float rectangle_x1, float rectangle_y1, float rectangle_x2, float rectangle_y2)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_float(buf, 4, rec_confidence);
    _mav_put_float(buf, 8, rectangle_x1);
    _mav_put_float(buf, 12, rectangle_y1);
    _mav_put_float(buf, 16, rectangle_x2);
    _mav_put_float(buf, 20, rectangle_y2);
    _mav_put_uint8_t(buf, 24, target_id);
    _mav_put_uint8_t(buf, 25, rec_type);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN);
#else
    mavlink_uat_recognize_status_t packet;
    packet.device_id = device_id;
    packet.rec_confidence = rec_confidence;
    packet.rectangle_x1 = rectangle_x1;
    packet.rectangle_y1 = rectangle_y1;
    packet.rectangle_x2 = rectangle_x2;
    packet.rectangle_y2 = rectangle_y2;
    packet.target_id = target_id;
    packet.rec_type = rec_type;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_CRC);
}

/**
 * @brief Pack a uat_recognize_status message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param device_id  payload id
 * @param target_id  
 * @param rec_type  
 * @param rec_confidence  
 * @param rectangle_x1  empty 
 * @param rectangle_y1  empty 
 * @param rectangle_x2  empty 
 * @param rectangle_y2  empty 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_recognize_status_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t device_id,uint8_t target_id,uint8_t rec_type,float rec_confidence,float rectangle_x1,float rectangle_y1,float rectangle_x2,float rectangle_y2)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_float(buf, 4, rec_confidence);
    _mav_put_float(buf, 8, rectangle_x1);
    _mav_put_float(buf, 12, rectangle_y1);
    _mav_put_float(buf, 16, rectangle_x2);
    _mav_put_float(buf, 20, rectangle_y2);
    _mav_put_uint8_t(buf, 24, target_id);
    _mav_put_uint8_t(buf, 25, rec_type);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN);
#else
    mavlink_uat_recognize_status_t packet;
    packet.device_id = device_id;
    packet.rec_confidence = rec_confidence;
    packet.rectangle_x1 = rectangle_x1;
    packet.rectangle_y1 = rectangle_y1;
    packet.rectangle_x2 = rectangle_x2;
    packet.rectangle_y2 = rectangle_y2;
    packet.target_id = target_id;
    packet.rec_type = rec_type;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_CRC);
}

/**
 * @brief Encode a uat_recognize_status struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_recognize_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_recognize_status_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_recognize_status_t* uat_recognize_status)
{
    return mavlink_msg_uat_recognize_status_pack(system_id, component_id, msg, uat_recognize_status->device_id, uat_recognize_status->target_id, uat_recognize_status->rec_type, uat_recognize_status->rec_confidence, uat_recognize_status->rectangle_x1, uat_recognize_status->rectangle_y1, uat_recognize_status->rectangle_x2, uat_recognize_status->rectangle_y2);
}

/**
 * @brief Encode a uat_recognize_status struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_recognize_status C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_recognize_status_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_recognize_status_t* uat_recognize_status)
{
    return mavlink_msg_uat_recognize_status_pack_chan(system_id, component_id, chan, msg, uat_recognize_status->device_id, uat_recognize_status->target_id, uat_recognize_status->rec_type, uat_recognize_status->rec_confidence, uat_recognize_status->rectangle_x1, uat_recognize_status->rectangle_y1, uat_recognize_status->rectangle_x2, uat_recognize_status->rectangle_y2);
}

/**
 * @brief Send a uat_recognize_status message
 * @param chan MAVLink channel to send the message
 *
 * @param device_id  payload id
 * @param target_id  
 * @param rec_type  
 * @param rec_confidence  
 * @param rectangle_x1  empty 
 * @param rectangle_y1  empty 
 * @param rectangle_x2  empty 
 * @param rectangle_y2  empty 
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_recognize_status_send(mavlink_channel_t chan, uint32_t device_id, uint8_t target_id, uint8_t rec_type, float rec_confidence, float rectangle_x1, float rectangle_y1, float rectangle_x2, float rectangle_y2)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_float(buf, 4, rec_confidence);
    _mav_put_float(buf, 8, rectangle_x1);
    _mav_put_float(buf, 12, rectangle_y1);
    _mav_put_float(buf, 16, rectangle_x2);
    _mav_put_float(buf, 20, rectangle_y2);
    _mav_put_uint8_t(buf, 24, target_id);
    _mav_put_uint8_t(buf, 25, rec_type);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS, buf, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_CRC);
#else
    mavlink_uat_recognize_status_t packet;
    packet.device_id = device_id;
    packet.rec_confidence = rec_confidence;
    packet.rectangle_x1 = rectangle_x1;
    packet.rectangle_y1 = rectangle_y1;
    packet.rectangle_x2 = rectangle_x2;
    packet.rectangle_y2 = rectangle_y2;
    packet.target_id = target_id;
    packet.rec_type = rec_type;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS, (const char *)&packet, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_CRC);
#endif
}

/**
 * @brief Send a uat_recognize_status message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_recognize_status_send_struct(mavlink_channel_t chan, const mavlink_uat_recognize_status_t* uat_recognize_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_recognize_status_send(chan, uat_recognize_status->device_id, uat_recognize_status->target_id, uat_recognize_status->rec_type, uat_recognize_status->rec_confidence, uat_recognize_status->rectangle_x1, uat_recognize_status->rectangle_y1, uat_recognize_status->rectangle_x2, uat_recognize_status->rectangle_y2);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS, (const char *)uat_recognize_status, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_recognize_status_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t device_id, uint8_t target_id, uint8_t rec_type, float rec_confidence, float rectangle_x1, float rectangle_y1, float rectangle_x2, float rectangle_y2)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_float(buf, 4, rec_confidence);
    _mav_put_float(buf, 8, rectangle_x1);
    _mav_put_float(buf, 12, rectangle_y1);
    _mav_put_float(buf, 16, rectangle_x2);
    _mav_put_float(buf, 20, rectangle_y2);
    _mav_put_uint8_t(buf, 24, target_id);
    _mav_put_uint8_t(buf, 25, rec_type);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS, buf, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_CRC);
#else
    mavlink_uat_recognize_status_t *packet = (mavlink_uat_recognize_status_t *)msgbuf;
    packet->device_id = device_id;
    packet->rec_confidence = rec_confidence;
    packet->rectangle_x1 = rectangle_x1;
    packet->rectangle_y1 = rectangle_y1;
    packet->rectangle_x2 = rectangle_x2;
    packet->rectangle_y2 = rectangle_y2;
    packet->target_id = target_id;
    packet->rec_type = rec_type;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS, (const char *)packet, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_MIN_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_RECOGNIZE_STATUS UNPACKING


/**
 * @brief Get field device_id from uat_recognize_status message
 *
 * @return  payload id
 */
static inline uint32_t mavlink_msg_uat_recognize_status_get_device_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field target_id from uat_recognize_status message
 *
 * @return  
 */
static inline uint8_t mavlink_msg_uat_recognize_status_get_target_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  24);
}

/**
 * @brief Get field rec_type from uat_recognize_status message
 *
 * @return  
 */
static inline uint8_t mavlink_msg_uat_recognize_status_get_rec_type(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint8_t(msg,  25);
}

/**
 * @brief Get field rec_confidence from uat_recognize_status message
 *
 * @return  
 */
static inline float mavlink_msg_uat_recognize_status_get_rec_confidence(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  4);
}

/**
 * @brief Get field rectangle_x1 from uat_recognize_status message
 *
 * @return  empty 
 */
static inline float mavlink_msg_uat_recognize_status_get_rectangle_x1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  8);
}

/**
 * @brief Get field rectangle_y1 from uat_recognize_status message
 *
 * @return  empty 
 */
static inline float mavlink_msg_uat_recognize_status_get_rectangle_y1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  12);
}

/**
 * @brief Get field rectangle_x2 from uat_recognize_status message
 *
 * @return  empty 
 */
static inline float mavlink_msg_uat_recognize_status_get_rectangle_x2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field rectangle_y2 from uat_recognize_status message
 *
 * @return  empty 
 */
static inline float mavlink_msg_uat_recognize_status_get_rectangle_y2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Decode a uat_recognize_status message into a struct
 *
 * @param msg The message to decode
 * @param uat_recognize_status C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_recognize_status_decode(const mavlink_message_t* msg, mavlink_uat_recognize_status_t* uat_recognize_status)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_recognize_status->device_id = mavlink_msg_uat_recognize_status_get_device_id(msg);
    uat_recognize_status->rec_confidence = mavlink_msg_uat_recognize_status_get_rec_confidence(msg);
    uat_recognize_status->rectangle_x1 = mavlink_msg_uat_recognize_status_get_rectangle_x1(msg);
    uat_recognize_status->rectangle_y1 = mavlink_msg_uat_recognize_status_get_rectangle_y1(msg);
    uat_recognize_status->rectangle_x2 = mavlink_msg_uat_recognize_status_get_rectangle_x2(msg);
    uat_recognize_status->rectangle_y2 = mavlink_msg_uat_recognize_status_get_rectangle_y2(msg);
    uat_recognize_status->target_id = mavlink_msg_uat_recognize_status_get_target_id(msg);
    uat_recognize_status->rec_type = mavlink_msg_uat_recognize_status_get_rec_type(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN? msg->len : MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN;
        memset(uat_recognize_status, 0, MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_LEN);
    memcpy(uat_recognize_status, _MAV_PAYLOAD(msg), len);
#endif
}
