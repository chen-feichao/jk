#pragma once
// MESSAGE UAT_PERIPHERAL_VERSION PACKING

#define MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION 229


typedef struct __mavlink_uat_peripheral_version_t {
 uint32_t device_type; /*<  */
 uint32_t device_id; /*<  */
 uint32_t firmware_version; /*<  */
 uint32_t firmware_git_hash; /*<  */
 uint32_t hardware_version; /*<  */
 uint8_t uid[18]; /*<  Unique device ID by hardware*/
} mavlink_uat_peripheral_version_t;

#define MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN 38
#define MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_MIN_LEN 38
#define MAVLINK_MSG_ID_229_LEN 38
#define MAVLINK_MSG_ID_229_MIN_LEN 38

#define MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_CRC 153
#define MAVLINK_MSG_ID_229_CRC 153

#define MAVLINK_MSG_UAT_PERIPHERAL_VERSION_FIELD_UID_LEN 18

#if MAVLINK_COMMAND_24BIT
#define MAVLINK_MESSAGE_INFO_UAT_PERIPHERAL_VERSION { \
    229, \
    "UAT_PERIPHERAL_VERSION", \
    6, \
    {  { "device_type", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_peripheral_version_t, device_type) }, \
         { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_uat_peripheral_version_t, device_id) }, \
         { "firmware_version", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_uat_peripheral_version_t, firmware_version) }, \
         { "firmware_git_hash", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_uat_peripheral_version_t, firmware_git_hash) }, \
         { "hardware_version", NULL, MAVLINK_TYPE_UINT32_T, 0, 16, offsetof(mavlink_uat_peripheral_version_t, hardware_version) }, \
         { "uid", NULL, MAVLINK_TYPE_UINT8_T, 18, 20, offsetof(mavlink_uat_peripheral_version_t, uid) }, \
         } \
}
#else
#define MAVLINK_MESSAGE_INFO_UAT_PERIPHERAL_VERSION { \
    "UAT_PERIPHERAL_VERSION", \
    6, \
    {  { "device_type", NULL, MAVLINK_TYPE_UINT32_T, 0, 0, offsetof(mavlink_uat_peripheral_version_t, device_type) }, \
         { "device_id", NULL, MAVLINK_TYPE_UINT32_T, 0, 4, offsetof(mavlink_uat_peripheral_version_t, device_id) }, \
         { "firmware_version", NULL, MAVLINK_TYPE_UINT32_T, 0, 8, offsetof(mavlink_uat_peripheral_version_t, firmware_version) }, \
         { "firmware_git_hash", NULL, MAVLINK_TYPE_UINT32_T, 0, 12, offsetof(mavlink_uat_peripheral_version_t, firmware_git_hash) }, \
         { "hardware_version", NULL, MAVLINK_TYPE_UINT32_T, 0, 16, offsetof(mavlink_uat_peripheral_version_t, hardware_version) }, \
         { "uid", NULL, MAVLINK_TYPE_UINT8_T, 18, 20, offsetof(mavlink_uat_peripheral_version_t, uid) }, \
         } \
}
#endif

/**
 * @brief Pack a uat_peripheral_version message
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 *
 * @param device_type  
 * @param device_id  
 * @param firmware_version  
 * @param firmware_git_hash  
 * @param hardware_version  
 * @param uid  Unique device ID by hardware
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_peripheral_version_pack(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg,
                               uint32_t device_type, uint32_t device_id, uint32_t firmware_version, uint32_t firmware_git_hash, uint32_t hardware_version, const uint8_t *uid)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN];
    _mav_put_uint32_t(buf, 0, device_type);
    _mav_put_uint32_t(buf, 4, device_id);
    _mav_put_uint32_t(buf, 8, firmware_version);
    _mav_put_uint32_t(buf, 12, firmware_git_hash);
    _mav_put_uint32_t(buf, 16, hardware_version);
    _mav_put_uint8_t_array(buf, 20, uid, 18);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN);
#else
    mavlink_uat_peripheral_version_t packet;
    packet.device_type = device_type;
    packet.device_id = device_id;
    packet.firmware_version = firmware_version;
    packet.firmware_git_hash = firmware_git_hash;
    packet.hardware_version = hardware_version;
    mav_array_memcpy(packet.uid, uid, sizeof(uint8_t)*18);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION;
    return mavlink_finalize_message(msg, system_id, component_id, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_MIN_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_CRC);
}

/**
 * @brief Pack a uat_peripheral_version message on a channel
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param device_type  
 * @param device_id  
 * @param firmware_version  
 * @param firmware_git_hash  
 * @param hardware_version  
 * @param uid  Unique device ID by hardware
 * @return length of the message in bytes (excluding serial stream start sign)
 */
static inline uint16_t mavlink_msg_uat_peripheral_version_pack_chan(uint8_t system_id, uint8_t component_id, uint8_t chan,
                               mavlink_message_t* msg,
                                   uint32_t device_type,uint32_t device_id,uint32_t firmware_version,uint32_t firmware_git_hash,uint32_t hardware_version,const uint8_t *uid)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN];
    _mav_put_uint32_t(buf, 0, device_type);
    _mav_put_uint32_t(buf, 4, device_id);
    _mav_put_uint32_t(buf, 8, firmware_version);
    _mav_put_uint32_t(buf, 12, firmware_git_hash);
    _mav_put_uint32_t(buf, 16, hardware_version);
    _mav_put_uint8_t_array(buf, 20, uid, 18);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), buf, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN);
#else
    mavlink_uat_peripheral_version_t packet;
    packet.device_type = device_type;
    packet.device_id = device_id;
    packet.firmware_version = firmware_version;
    packet.firmware_git_hash = firmware_git_hash;
    packet.hardware_version = hardware_version;
    mav_array_memcpy(packet.uid, uid, sizeof(uint8_t)*18);
        memcpy(_MAV_PAYLOAD_NON_CONST(msg), &packet, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN);
#endif

    msg->msgid = MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION;
    return mavlink_finalize_message_chan(msg, system_id, component_id, chan, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_MIN_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_CRC);
}

/**
 * @brief Encode a uat_peripheral_version struct
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param msg The MAVLink message to compress the data into
 * @param uat_peripheral_version C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_peripheral_version_encode(uint8_t system_id, uint8_t component_id, mavlink_message_t* msg, const mavlink_uat_peripheral_version_t* uat_peripheral_version)
{
    return mavlink_msg_uat_peripheral_version_pack(system_id, component_id, msg, uat_peripheral_version->device_type, uat_peripheral_version->device_id, uat_peripheral_version->firmware_version, uat_peripheral_version->firmware_git_hash, uat_peripheral_version->hardware_version, uat_peripheral_version->uid);
}

/**
 * @brief Encode a uat_peripheral_version struct on a channel
 *
 * @param system_id ID of this system
 * @param component_id ID of this component (e.g. 200 for IMU)
 * @param chan The MAVLink channel this message will be sent over
 * @param msg The MAVLink message to compress the data into
 * @param uat_peripheral_version C-struct to read the message contents from
 */
static inline uint16_t mavlink_msg_uat_peripheral_version_encode_chan(uint8_t system_id, uint8_t component_id, uint8_t chan, mavlink_message_t* msg, const mavlink_uat_peripheral_version_t* uat_peripheral_version)
{
    return mavlink_msg_uat_peripheral_version_pack_chan(system_id, component_id, chan, msg, uat_peripheral_version->device_type, uat_peripheral_version->device_id, uat_peripheral_version->firmware_version, uat_peripheral_version->firmware_git_hash, uat_peripheral_version->hardware_version, uat_peripheral_version->uid);
}

/**
 * @brief Send a uat_peripheral_version message
 * @param chan MAVLink channel to send the message
 *
 * @param device_type  
 * @param device_id  
 * @param firmware_version  
 * @param firmware_git_hash  
 * @param hardware_version  
 * @param uid  Unique device ID by hardware
 */
#ifdef MAVLINK_USE_CONVENIENCE_FUNCTIONS

static inline void mavlink_msg_uat_peripheral_version_send(mavlink_channel_t chan, uint32_t device_type, uint32_t device_id, uint32_t firmware_version, uint32_t firmware_git_hash, uint32_t hardware_version, const uint8_t *uid)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char buf[MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN];
    _mav_put_uint32_t(buf, 0, device_type);
    _mav_put_uint32_t(buf, 4, device_id);
    _mav_put_uint32_t(buf, 8, firmware_version);
    _mav_put_uint32_t(buf, 12, firmware_git_hash);
    _mav_put_uint32_t(buf, 16, hardware_version);
    _mav_put_uint8_t_array(buf, 20, uid, 18);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION, buf, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_MIN_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_CRC);
#else
    mavlink_uat_peripheral_version_t packet;
    packet.device_type = device_type;
    packet.device_id = device_id;
    packet.firmware_version = firmware_version;
    packet.firmware_git_hash = firmware_git_hash;
    packet.hardware_version = hardware_version;
    mav_array_memcpy(packet.uid, uid, sizeof(uint8_t)*18);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION, (const char *)&packet, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_MIN_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_CRC);
#endif
}

/**
 * @brief Send a uat_peripheral_version message
 * @param chan MAVLink channel to send the message
 * @param struct The MAVLink struct to serialize
 */
static inline void mavlink_msg_uat_peripheral_version_send_struct(mavlink_channel_t chan, const mavlink_uat_peripheral_version_t* uat_peripheral_version)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    mavlink_msg_uat_peripheral_version_send(chan, uat_peripheral_version->device_type, uat_peripheral_version->device_id, uat_peripheral_version->firmware_version, uat_peripheral_version->firmware_git_hash, uat_peripheral_version->hardware_version, uat_peripheral_version->uid);
#else
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION, (const char *)uat_peripheral_version, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_MIN_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_CRC);
#endif
}

#if MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN <= MAVLINK_MAX_PAYLOAD_LEN
/*
  This variant of _send() can be used to save stack space by re-using
  memory from the receive buffer.  The caller provides a
  mavlink_message_t which is the size of a full mavlink message. This
  is usually the receive buffer for the channel, and allows a reply to an
  incoming message with minimum stack space usage.
 */
static inline void mavlink_msg_uat_peripheral_version_send_buf(mavlink_message_t *msgbuf, mavlink_channel_t chan,  uint32_t device_type, uint32_t device_id, uint32_t firmware_version, uint32_t firmware_git_hash, uint32_t hardware_version, const uint8_t *uid)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    char *buf = (char *)msgbuf;
    _mav_put_uint32_t(buf, 0, device_type);
    _mav_put_uint32_t(buf, 4, device_id);
    _mav_put_uint32_t(buf, 8, firmware_version);
    _mav_put_uint32_t(buf, 12, firmware_git_hash);
    _mav_put_uint32_t(buf, 16, hardware_version);
    _mav_put_uint8_t_array(buf, 20, uid, 18);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION, buf, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_MIN_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_CRC);
#else
    mavlink_uat_peripheral_version_t *packet = (mavlink_uat_peripheral_version_t *)msgbuf;
    packet->device_type = device_type;
    packet->device_id = device_id;
    packet->firmware_version = firmware_version;
    packet->firmware_git_hash = firmware_git_hash;
    packet->hardware_version = hardware_version;
    mav_array_memcpy(packet->uid, uid, sizeof(uint8_t)*18);
    _mav_finalize_message_chan_send(chan, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION, (const char *)packet, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_MIN_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_CRC);
#endif
}
#endif

#endif

// MESSAGE UAT_PERIPHERAL_VERSION UNPACKING


/**
 * @brief Get field device_type from uat_peripheral_version message
 *
 * @return  
 */
static inline uint32_t mavlink_msg_uat_peripheral_version_get_device_type(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  0);
}

/**
 * @brief Get field device_id from uat_peripheral_version message
 *
 * @return  
 */
static inline uint32_t mavlink_msg_uat_peripheral_version_get_device_id(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  4);
}

/**
 * @brief Get field firmware_version from uat_peripheral_version message
 *
 * @return  
 */
static inline uint32_t mavlink_msg_uat_peripheral_version_get_firmware_version(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  8);
}

/**
 * @brief Get field firmware_git_hash from uat_peripheral_version message
 *
 * @return  
 */
static inline uint32_t mavlink_msg_uat_peripheral_version_get_firmware_git_hash(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  12);
}

/**
 * @brief Get field hardware_version from uat_peripheral_version message
 *
 * @return  
 */
static inline uint32_t mavlink_msg_uat_peripheral_version_get_hardware_version(const mavlink_message_t* msg)
{
    return _MAV_RETURN_uint32_t(msg,  16);
}

/**
 * @brief Get field uid from uat_peripheral_version message
 *
 * @return  Unique device ID by hardware
 */
static inline uint16_t mavlink_msg_uat_peripheral_version_get_uid(const mavlink_message_t* msg, uint8_t *uid)
{
    return _MAV_RETURN_uint8_t_array(msg, uid, 18,  20);
}

/**
 * @brief Decode a uat_peripheral_version message into a struct
 *
 * @param msg The message to decode
 * @param uat_peripheral_version C-struct to decode the message contents into
 */
static inline void mavlink_msg_uat_peripheral_version_decode(const mavlink_message_t* msg, mavlink_uat_peripheral_version_t* uat_peripheral_version)
{
#if MAVLINK_NEED_BYTE_SWAP || !MAVLINK_ALIGNED_FIELDS
    uat_peripheral_version->device_type = mavlink_msg_uat_peripheral_version_get_device_type(msg);
    uat_peripheral_version->device_id = mavlink_msg_uat_peripheral_version_get_device_id(msg);
    uat_peripheral_version->firmware_version = mavlink_msg_uat_peripheral_version_get_firmware_version(msg);
    uat_peripheral_version->firmware_git_hash = mavlink_msg_uat_peripheral_version_get_firmware_git_hash(msg);
    uat_peripheral_version->hardware_version = mavlink_msg_uat_peripheral_version_get_hardware_version(msg);
    mavlink_msg_uat_peripheral_version_get_uid(msg, uat_peripheral_version->uid);
#else
        uint8_t len = msg->len < MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN? msg->len : MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN;
        memset(uat_peripheral_version, 0, MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_LEN);
    memcpy(uat_peripheral_version, _MAV_PAYLOAD(msg), len);
#endif
}
