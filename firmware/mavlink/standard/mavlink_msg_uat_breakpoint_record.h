#pragma once
// MESSAGE UAT_BREAKPOINT_RECORD PACKING

#define MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD 191


typedef struct __mavlink_uat_breakpoint_record_t {
 int32_t breakpoint_lat; /*<  latitude in degrees * 10^7 */
 int32_t breakpoint_lon; /*<  longitude in degrees * 10^7 */
 int16_t breakpoint_alt; /*<  alt meter * 10^2*/
 uint16_t mission_index; /*<  */
 int16_t reserve1; /*<  */
 int16_t reserve2; /*<  */
 int16_t reserve3; /*<  */
} mavlink_uat_breakpoint_record_t;

#define MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN 18
#define MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_MIN_LEN 18
#define MAVLINK_MSG_ID_191_LEN 18
#define MAVLINK_MSG_ID_191_MIN_LEN 18

#define MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_CRC 162
#define MAVLINK_MSG_ID_191_CRC 162



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_BREAKPOINT_RECORD { \
    191, \
    "UAT_BREAKPOINT_RECORD", \
    7, \
    {  { "breakpoint_lat", NULL, MAVLINK_TYPE_INT32_T, 0, 0, offsetof(mavlink_uat_breakpoint_record_t, breakpoint_lat) }, \
         { "breakpoint_lon", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_uat_breakpoint_record_t, breakpoint_lon) }, \
         { "breakpoint_alt", NULL, MAVLINK_TYPE_INT16_T, 0, 8, offsetof(mavlink_uat_breakpoint_record_t, breakpoint_alt) }, \
         { "mission_index", NULL, MAVLINK_TYPE_UINT16_T, 0, 10, offsetof(mavlink_uat_breakpoint_record_t, mission_index) }, \
         { "reserve1", NULL, MAVLINK_TYPE_INT16_T, 0, 12, offsetof(mavlink_uat_breakpoint_record_t, reserve1) }, \
         { "reserve2", NULL, MAVLINK_TYPE_INT16_T, 0, 14, offsetof(mavlink_uat_breakpoint_record_t, reserve2) }, \
         { "reserve3", NULL, MAVLINK_TYPE_INT16_T, 0, 16, offsetof(mavlink_uat_breakpoint_record_t, reserve3) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_BREAKPOINT_RECORD { \
    "UAT_BREAKPOINT_RECORD", \
    7, \
    {  { "breakpoint_lat", NULL, MAVLINK_TYPE_INT32_T, 0, 0, offsetof(mavlink_uat_breakpoint_record_t, breakpoint_lat) }, \
         { "breakpoint_lon", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_uat_breakpoint_record_t, breakpoint_lon) }, \
         { "breakpoint_alt", NULL, MAVLINK_TYPE_INT16_T, 0, 8, offsetof(mavlink_uat_breakpoint_record_t, breakpoint_alt) }, \
         { "mission_index", NULL, MAVLINK_TYPE_UINT16_T, 0, 10, offsetof(mavlink_uat_breakpoint_record_t, mission_index) }, \
         { "reserve1", NULL, MAVLINK_TYPE_INT16_T, 0, 12, offsetof(mavlink_uat_breakpoint_record_t, reserve1) }, \
         { "reserve2", NULL, MAVLINK_TYPE_INT16_T, 0, 14, offsetof(mavlink_uat_breakpoint_record_t, reserve2) }, \
         { "reserve3", NULL, MAVLINK_TYPE_INT16_T, 0, 16, offsetof(mavlink_uat_breakpoint_record_t, reserve3) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_breakpoint_record message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param breakpoint_lat  latitude in degrees * 10^7 
 * @param breakpoint_lon  longitude in degrees * 10^7 
 * @param breakpoint_alt  alt meter * 10^2
 * @param mission_index  
 * @param reserve1  
 * @param reserve2  
 * @param reserve3  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_breakpoint_record_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               int32_t breakpoint_lat, int32_t breakpoint_lon, int16_t breakpoint_alt, uint16_t mission_index, int16_t reserve1, int16_t reserve2, int16_t reserve3)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN];
    _mav_put_int32_t(buf, 0, breakpoint_lat);
    _mav_put_int32_t(buf, 4, breakpoint_lon);
    _mav_put_int16_t(buf, 8, breakpoint_alt);
    _mav_put_uint16_t(buf, 10, mission_index);
    _mav_put_int16_t(buf, 12, reserve1);
    _mav_put_int16_t(buf, 14, reserve2);
    _mav_put_int16_t(buf, 16, reserve3);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN);
#else
    mavlink_uat_breakpoint_record_t packet;
    packet.breakpoint_lat = breakpoint_lat;
    packet.breakpoint_lon = breakpoint_lon;
    packet.breakpoint_alt = breakpoint_alt;
    packet.mission_index = mission_index;
    packet.reserve1 = reserve1;
    packet.reserve2 = reserve2;
    packet.reserve3 = reserve3;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_MIN_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_CRC);
}

/**
 * @brief Pack a uat_breakpoint_record message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param breakpoint_lat  latitude in degrees * 10^7 
 * @param breakpoint_lon  longitude in degrees * 10^7 
 * @param breakpoint_alt  alt meter * 10^2
 * @param mission_index  
 * @param reserve1  
 * @param reserve2  
 * @param reserve3  
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_breakpoint_record_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   int32_t breakpoint_lat,int32_t breakpoint_lon,int16_t breakpoint_alt,uint16_t mission_index,int16_t reserve1,int16_t reserve2,int16_t reserve3)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN];
    _mav_put_int32_t(buf, 0, breakpoint_lat);
    _mav_put_int32_t(buf, 4, breakpoint_lon);
    _mav_put_int16_t(buf, 8, breakpoint_alt);
    _mav_put_uint16_t(buf, 10, mission_index);
    _mav_put_int16_t(buf, 12, reserve1);
    _mav_put_int16_t(buf, 14, reserve2);
    _mav_put_int16_t(buf, 16, reserve3);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN);
#else
    mavlink_uat_breakpoint_record_t packet;
    packet.breakpoint_lat = breakpoint_lat;
    packet.breakpoint_lon = breakpoint_lon;
    packet.breakpoint_alt = breakpoint_alt;
    packet.mission_index = mission_index;
    packet.reserve1 = reserve1;
    packet.reserve2 = reserve2;
    packet.reserve3 = reserve3;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_MIN_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_CRC);
}

/**
 * @brief Encode a uat_breakpoint_record struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_breakpoint_record C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_breakpoint_record_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_breakpoint_record_t* uat_breakpoint_record)
{
    return mavlink_msg_uat_breakpoint_record_pack(system_id, component_id, msg, uat_breakpoint_record->breakpoint_lat, uat_breakpoint_record->breakpoint_lon, uat_breakpoint_record->breakpoint_alt, uat_breakpoint_record->mission_index, uat_breakpoint_record->reserve1, uat_breakpoint_record->reserve2, uat_breakpoint_record->reserve3);
}

/**
 * @brief Encode a uat_breakpoint_record struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_breakpoint_record C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_breakpoint_record_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_breakpoint_record_t* uat_breakpoint_record)
{
    return mavlink_msg_uat_breakpoint_record_pack_chan(system_id, component_id, chan, msg, uat_breakpoint_record->breakpoint_lat, uat_breakpoint_record->breakpoint_lon, uat_breakpoint_record->breakpoint_alt, uat_breakpoint_record->mission_index, uat_breakpoint_record->reserve1, uat_breakpoint_record->reserve2, uat_breakpoint_record->reserve3);
}

/**
 * @brief Send a uat_breakpoint_record message
 * @param chan MAVLink channel to send the message
 *
 * @param breakpoint_lat  latitude in degrees * 10^7 
 * @param breakpoint_lon  longitude in degrees * 10^7 
 * @param breakpoint_alt  alt meter * 10^2
 * @param mission_index  
 * @param reserve1  
 * @param reserve2  
 * @param reserve3  
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_breakpoint_record_send(mavlink_channel_t chan, int32_t breakpoint_lat, int32_t breakpoint_lon, int16_t breakpoint_alt, uint16_t mission_index, int16_t reserve1, int16_t reserve2, int16_t reserve3)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN];
    _mav_put_int32_t(buf, 0, breakpoint_lat);
    _mav_put_int32_t(buf, 4, breakpoint_lon);
    _mav_put_int16_t(buf, 8, breakpoint_alt);
    _mav_put_uint16_t(buf, 10, mission_index);
    _mav_put_int16_t(buf, 12, reserve1);
    _mav_put_int16_t(buf, 14, reserve2);
    _mav_put_int16_t(buf, 16, reserve3);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD, buf, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_MIN_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_CRC);
#else
    mavlink_uat_breakpoint_record_t packet;
    packet.breakpoint_lat = breakpoint_lat;
    packet.breakpoint_lon = breakpoint_lon;
    packet.breakpoint_alt = breakpoint_alt;
    packet.mission_index = mission_index;
    packet.reserve1 = reserve1;
    packet.reserve2 = reserve2;
    packet.reserve3 = reserve3;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD, (const char *)&packet, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_MIN_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_CRC);
#endif
}

/**
 * @brief Send a uat_breakpoint_record message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_breakpoint_record_send_struct(mavlink_channel_t chan, const mavlink_uat_breakpoint_record_t* uat_breakpoint_record)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_breakpoint_record_send(chan, uat_breakpoint_record->breakpoint_lat, uat_breakpoint_record->breakpoint_lon, uat_breakpoint_record->breakpoint_alt, uat_breakpoint_record->mission_index, uat_breakpoint_record->reserve1, uat_breakpoint_record->reserve2, uat_breakpoint_record->reserve3);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD, (const char *)uat_breakpoint_record, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_MIN_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_breakpoint_record_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  int32_t breakpoint_lat, int32_t breakpoint_lon, int16_t breakpoint_alt, uint16_t mission_index, int16_t reserve1, int16_t reserve2, int16_t reserve3)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_int32_t(buf, 0, breakpoint_lat);
    _mav_put_int32_t(buf, 4, breakpoint_lon);
    _mav_put_int16_t(buf, 8, breakpoint_alt);
    _mav_put_uint16_t(buf, 10, mission_index);
    _mav_put_int16_t(buf, 12, reserve1);
    _mav_put_int16_t(buf, 14, reserve2);
    _mav_put_int16_t(buf, 16, reserve3);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD, buf, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_MIN_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_CRC);
#else
    mavlink_uat_breakpoint_record_t *packet = (mavlink_uat_breakpoint_record_t *)msgbuf;
    packet->breakpoint_lat = breakpoint_lat;
    packet->breakpoint_lon = breakpoint_lon;
    packet->breakpoint_alt = breakpoint_alt;
    packet->mission_index = mission_index;
    packet->reserve1 = reserve1;
    packet->reserve2 = reserve2;
    packet->reserve3 = reserve3;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD, (const char *)packet, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_MIN_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_BREAKPOINT_RECORD UNPACKING


/**
 * @brief Get field breakpoint_lat from uat_breakpoint_record message
 *
 * @return  latitude in degrees * 10^7 
 */
static inline int32_t mavlink_msg_uat_breakpoint_record_get_breakpoint_lat(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  0);
}

/**
 * @brief Get field breakpoint_lon from uat_breakpoint_record message
 *
 * @return  longitude in degrees * 10^7 
 */
static inline int32_t mavlink_msg_uat_breakpoint_record_get_breakpoint_lon(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  4);
}

/**
 * @brief Get field breakpoint_alt from uat_breakpoint_record message
 *
 * @return  alt meter * 10^2
 */
static inline int16_t mavlink_msg_uat_breakpoint_record_get_breakpoint_alt(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  8);
}

/**
 * @brief Get field mission_index from uat_breakpoint_record message
 *
 * @return  
 */
static inline uint16_t mavlink_msg_uat_breakpoint_record_get_mission_index(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  10);
}

/**
 * @brief Get field reserve1 from uat_breakpoint_record message
 *
 * @return  
 */
static inline int16_t mavlink_msg_uat_breakpoint_record_get_reserve1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  12);
}

/**
 * @brief Get field reserve2 from uat_breakpoint_record message
 *
 * @return  
 */
static inline int16_t mavlink_msg_uat_breakpoint_record_get_reserve2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  14);
}

/**
 * @brief Get field reserve3 from uat_breakpoint_record message
 *
 * @return  
 */
static inline int16_t mavlink_msg_uat_breakpoint_record_get_reserve3(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int16_t(msg,  16);
}

/**
 * @brief Decode a uat_breakpoint_record message into a struct
 *
 * @param msg The message to decode
 * @param uat_breakpoint_record C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_breakpoint_record_decode(const mavlink_message_t* msg, mavlink_uat_breakpoint_record_t* uat_breakpoint_record)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_breakpoint_record->breakpoint_lat = mavlink_msg_uat_breakpoint_record_get_breakpoint_lat(msg);
    uat_breakpoint_record->breakpoint_lon = mavlink_msg_uat_breakpoint_record_get_breakpoint_lon(msg);
    uat_breakpoint_record->breakpoint_alt = mavlink_msg_uat_breakpoint_record_get_breakpoint_alt(msg);
    uat_breakpoint_record->mission_index = mavlink_msg_uat_breakpoint_record_get_mission_index(msg);
    uat_breakpoint_record->reserve1 = mavlink_msg_uat_breakpoint_record_get_reserve1(msg);
    uat_breakpoint_record->reserve2 = mavlink_msg_uat_breakpoint_record_get_reserve2(msg);
    uat_breakpoint_record->reserve3 = mavlink_msg_uat_breakpoint_record_get_reserve3(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN? msg->len : MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN;
        memset(uat_breakpoint_record, 0, MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_LEN);
    memcpy(uat_breakpoint_record, _MAV_PAYLOAD(msg), len);
#endif
}
