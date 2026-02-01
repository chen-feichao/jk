#pragma once
// MESSAGE UAT_MOUNT_CONTROL_ACK PACKING

#define MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK 183


typedef struct __mavlink_uat_mount_control_ack_t {
 uint32_t device_id; /*<  payload id*/
 int32_t param1; /*<  Empty */
 int32_t param2; /*<  Empty */
 int32_t param3; /*<  Empty */
 float param4; /*<  Empty */
 float param5; /*<  Empty */
 float param6; /*<  Empty */
 float param7; /*<  Empty */
 uint16_t command; /*<  Empty */
} mavlink_uat_mount_control_ack_t;

#define MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN 34
#define MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_MIN_LEN 34
#define MAVLINK_MSG_ID_183_LEN 34
#define MAVLINK_MSG_ID_183_MIN_LEN 34

#define MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_CRC 218
#define MAVLINK_MSG_ID_183_CRC 218



#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_MOUNT_CONTROL_ACK { \
    183, \
    "UAT_MOUNT_CONTROL_ACK", \
    9, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_mount_control_ack_t, device_id) }, \
         { "command", NULL, MAVLINK_TYPE_UINT16_T, 0, 32, offsetof(mavlink_uat_mount_control_ack_t, command) }, \
         { "param1", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_uat_mount_control_ack_t, param1) }, \
         { "param2", NULL, MAVLINK_TYPE_INT32_T, 0, 8, offsetof(mavlink_uat_mount_control_ack_t, param2) }, \
         { "param3", NULL, MAVLINK_TYPE_INT32_T, 0, 12, offsetof(mavlink_uat_mount_control_ack_t, param3) }, \
         { "param4", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_uat_mount_control_ack_t, param4) }, \
         { "param5", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_uat_mount_control_ack_t, param5) }, \
         { "param6", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_uat_mount_control_ack_t, param6) }, \
         { "param7", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_uat_mount_control_ack_t, param7) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_MOUNT_CONTROL_ACK { \
    "UAT_MOUNT_CONTROL_ACK", \
    9, \
    {  { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_mount_control_ack_t, device_id) }, \
         { "command", NULL, MAVLINK_TYPE_UINT16_T, 0, 32, offsetof(mavlink_uat_mount_control_ack_t, command) }, \
         { "param1", NULL, MAVLINK_TYPE_INT32_T, 0, 4, offsetof(mavlink_uat_mount_control_ack_t, param1) }, \
         { "param2", NULL, MAVLINK_TYPE_INT32_T, 0, 8, offsetof(mavlink_uat_mount_control_ack_t, param2) }, \
         { "param3", NULL, MAVLINK_TYPE_INT32_T, 0, 12, offsetof(mavlink_uat_mount_control_ack_t, param3) }, \
         { "param4", NULL, MAVLINK_TYPE_FLOAT, 0, 16, offsetof(mavlink_uat_mount_control_ack_t, param4) }, \
         { "param5", NULL, MAVLINK_TYPE_FLOAT, 0, 20, offsetof(mavlink_uat_mount_control_ack_t, param5) }, \
         { "param6", NULL, MAVLINK_TYPE_FLOAT, 0, 24, offsetof(mavlink_uat_mount_control_ack_t, param6) }, \
         { "param7", NULL, MAVLINK_TYPE_FLOAT, 0, 28, offsetof(mavlink_uat_mount_control_ack_t, param7) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_mount_control_ack message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param device_id  payload id
 * @param command  Empty 
 * @param param1  Empty 
 * @param param2  Empty 
 * @param param3  Empty 
 * @param param4  Empty 
 * @param param5  Empty 
 * @param param6  Empty 
 * @param param7  Empty 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_mount_control_ack_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t device_id, uint16_t command, int32_t param1, int32_t param2, int32_t param3, float param4, float param5, float param6, float param7)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_int32_t(buf, 4, param1);
    _mav_put_int32_t(buf, 8, param2);
    _mav_put_int32_t(buf, 12, param3);
    _mav_put_float(buf, 16, param4);
    _mav_put_float(buf, 20, param5);
    _mav_put_float(buf, 24, param6);
    _mav_put_float(buf, 28, param7);
    _mav_put_uint16_t(buf, 32, command);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN);
#else
    mavlink_uat_mount_control_ack_t packet;
    packet.device_id = device_id;
    packet.param1 = param1;
    packet.param2 = param2;
    packet.param3 = param3;
    packet.param4 = param4;
    packet.param5 = param5;
    packet.param6 = param6;
    packet.param7 = param7;
    packet.command = command;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_CRC);
}

/**
 * @brief Pack a uat_mount_control_ack message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param device_id  payload id
 * @param command  Empty 
 * @param param1  Empty 
 * @param param2  Empty 
 * @param param3  Empty 
 * @param param4  Empty 
 * @param param5  Empty 
 * @param param6  Empty 
 * @param param7  Empty 
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_mount_control_ack_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t device_id,uint16_t command,int32_t param1,int32_t param2,int32_t param3,float param4,float param5,float param6,float param7)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_int32_t(buf, 4, param1);
    _mav_put_int32_t(buf, 8, param2);
    _mav_put_int32_t(buf, 12, param3);
    _mav_put_float(buf, 16, param4);
    _mav_put_float(buf, 20, param5);
    _mav_put_float(buf, 24, param6);
    _mav_put_float(buf, 28, param7);
    _mav_put_uint16_t(buf, 32, command);

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN);
#else
    mavlink_uat_mount_control_ack_t packet;
    packet.device_id = device_id;
    packet.param1 = param1;
    packet.param2 = param2;
    packet.param3 = param3;
    packet.param4 = param4;
    packet.param5 = param5;
    packet.param6 = param6;
    packet.param7 = param7;
    packet.command = command;

        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_CRC);
}

/**
 * @brief Encode a uat_mount_control_ack struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_mount_control_ack C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_mount_control_ack_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_mount_control_ack_t* uat_mount_control_ack)
{
    return mavlink_msg_uat_mount_control_ack_pack(system_id, component_id, msg, uat_mount_control_ack->device_id, uat_mount_control_ack->command, uat_mount_control_ack->param1, uat_mount_control_ack->param2, uat_mount_control_ack->param3, uat_mount_control_ack->param4, uat_mount_control_ack->param5, uat_mount_control_ack->param6, uat_mount_control_ack->param7);
}

/**
 * @brief Encode a uat_mount_control_ack struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_mount_control_ack C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_mount_control_ack_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_mount_control_ack_t* uat_mount_control_ack)
{
    return mavlink_msg_uat_mount_control_ack_pack_chan(system_id, component_id, chan, msg, uat_mount_control_ack->device_id, uat_mount_control_ack->command, uat_mount_control_ack->param1, uat_mount_control_ack->param2, uat_mount_control_ack->param3, uat_mount_control_ack->param4, uat_mount_control_ack->param5, uat_mount_control_ack->param6, uat_mount_control_ack->param7);
}

/**
 * @brief Send a uat_mount_control_ack message
 * @param chan MAVLink channel to send the message
 *
 * @param device_id  payload id
 * @param command  Empty 
 * @param param1  Empty 
 * @param param2  Empty 
 * @param param3  Empty 
 * @param param4  Empty 
 * @param param5  Empty 
 * @param param6  Empty 
 * @param param7  Empty 
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_mount_control_ack_send(mavlink_channel_t chan, uint32_t device_id, uint16_t command, int32_t param1, int32_t param2, int32_t param3, float param4, float param5, float param6, float param7)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN];
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_int32_t(buf, 4, param1);
    _mav_put_int32_t(buf, 8, param2);
    _mav_put_int32_t(buf, 12, param3);
    _mav_put_float(buf, 16, param4);
    _mav_put_float(buf, 20, param5);
    _mav_put_float(buf, 24, param6);
    _mav_put_float(buf, 28, param7);
    _mav_put_uint16_t(buf, 32, command);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK, buf, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_CRC);
#else
    mavlink_uat_mount_control_ack_t packet;
    packet.device_id = device_id;
    packet.param1 = param1;
    packet.param2 = param2;
    packet.param3 = param3;
    packet.param4 = param4;
    packet.param5 = param5;
    packet.param6 = param6;
    packet.param7 = param7;
    packet.command = command;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK, (const char *)&packet, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_CRC);
#endif
}

/**
 * @brief Send a uat_mount_control_ack message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_mount_control_ack_send_struct(mavlink_channel_t chan, const mavlink_uat_mount_control_ack_t* uat_mount_control_ack)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_mount_control_ack_send(chan, uat_mount_control_ack->device_id, uat_mount_control_ack->command, uat_mount_control_ack->param1, uat_mount_control_ack->param2, uat_mount_control_ack->param3, uat_mount_control_ack->param4, uat_mount_control_ack->param5, uat_mount_control_ack->param6, uat_mount_control_ack->param7);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK, (const char *)uat_mount_control_ack, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_mount_control_ack_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t device_id, uint16_t command, int32_t param1, int32_t param2, int32_t param3, float param4, float param5, float param6, float param7)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, device_id);
    _mav_put_int32_t(buf, 4, param1);
    _mav_put_int32_t(buf, 8, param2);
    _mav_put_int32_t(buf, 12, param3);
    _mav_put_float(buf, 16, param4);
    _mav_put_float(buf, 20, param5);
    _mav_put_float(buf, 24, param6);
    _mav_put_float(buf, 28, param7);
    _mav_put_uint16_t(buf, 32, command);

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK, buf, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_CRC);
#else
    mavlink_uat_mount_control_ack_t *packet = (mavlink_uat_mount_control_ack_t *)msgbuf;
    packet->device_id = device_id;
    packet->param1 = param1;
    packet->param2 = param2;
    packet->param3 = param3;
    packet->param4 = param4;
    packet->param5 = param5;
    packet->param6 = param6;
    packet->param7 = param7;
    packet->command = command;

    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK, (const char *)packet, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_MIN_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_MOUNT_CONTROL_ACK UNPACKING


/**
 * @brief Get field device_id from uat_mount_control_ack message
 *
 * @return  payload id
 */
static inline uint32_t mavlink_msg_uat_mount_control_ack_get_device_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field command from uat_mount_control_ack message
 *
 * @return  Empty 
 */
static inline uint16_t mavlink_msg_uat_mount_control_ack_get_command(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint16_t(msg,  32);
}

/**
 * @brief Get field param1 from uat_mount_control_ack message
 *
 * @return  Empty 
 */
static inline int32_t mavlink_msg_uat_mount_control_ack_get_param1(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  4);
}

/**
 * @brief Get field param2 from uat_mount_control_ack message
 *
 * @return  Empty 
 */
static inline int32_t mavlink_msg_uat_mount_control_ack_get_param2(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  8);
}

/**
 * @brief Get field param3 from uat_mount_control_ack message
 *
 * @return  Empty 
 */
static inline int32_t mavlink_msg_uat_mount_control_ack_get_param3(const mavlink_message_t* msg)
{
    return _MAV_RETURN_int32_t(msg,  12);
}

/**
 * @brief Get field param4 from uat_mount_control_ack message
 *
 * @return  Empty 
 */
static inline float mavlink_msg_uat_mount_control_ack_get_param4(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  16);
}

/**
 * @brief Get field param5 from uat_mount_control_ack message
 *
 * @return  Empty 
 */
static inline float mavlink_msg_uat_mount_control_ack_get_param5(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  20);
}

/**
 * @brief Get field param6 from uat_mount_control_ack message
 *
 * @return  Empty 
 */
static inline float mavlink_msg_uat_mount_control_ack_get_param6(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  24);
}

/**
 * @brief Get field param7 from uat_mount_control_ack message
 *
 * @return  Empty 
 */
static inline float mavlink_msg_uat_mount_control_ack_get_param7(const mavlink_message_t* msg)
{
    return _MAV_RETURN_float(msg,  28);
}

/**
 * @brief Decode a uat_mount_control_ack message into a struct
 *
 * @param msg The message to decode
 * @param uat_mount_control_ack C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_mount_control_ack_decode(const mavlink_message_t* msg, mavlink_uat_mount_control_ack_t* uat_mount_control_ack)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_mount_control_ack->device_id = mavlink_msg_uat_mount_control_ack_get_device_id(msg);
    uat_mount_control_ack->param1 = mavlink_msg_uat_mount_control_ack_get_param1(msg);
    uat_mount_control_ack->param2 = mavlink_msg_uat_mount_control_ack_get_param2(msg);
    uat_mount_control_ack->param3 = mavlink_msg_uat_mount_control_ack_get_param3(msg);
    uat_mount_control_ack->param4 = mavlink_msg_uat_mount_control_ack_get_param4(msg);
    uat_mount_control_ack->param5 = mavlink_msg_uat_mount_control_ack_get_param5(msg);
    uat_mount_control_ack->param6 = mavlink_msg_uat_mount_control_ack_get_param6(msg);
    uat_mount_control_ack->param7 = mavlink_msg_uat_mount_control_ack_get_param7(msg);
    uat_mount_control_ack->command = mavlink_msg_uat_mount_control_ack_get_command(msg);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN? msg->len : MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN;
        memset(uat_mount_control_ack, 0, MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_LEN);
    memcpy(uat_mount_control_ack, _MAV_PAYLOAD(msg), len);
#endif
}
