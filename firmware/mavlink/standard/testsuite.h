/** @file
 *    @brief MAVLink comm protocol testsuite generated from standard.xml
 *    @see https://mavlink.io/en/
 */
#pragma once
#ifndef STANDARD_TESTSUITE_H
#define STANDARD_TESTSUITE_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MAVLINK_TEST_ALL
#define MAVLINK_TEST_ALL
static void mavlink_test_common(uint8_t, uint8_t, mavlink_message_t *last_msg);
static void mavlink_test_standard(uint8_t, uint8_t, mavlink_message_t *last_msg);

static void mavlink_test_all(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
    mavlink_test_common(system_id, component_id, last_msg);
    mavlink_test_standard(system_id, component_id, last_msg);
}
#endif

#include "../common/testsuite.h"


static void mavlink_test_uat_mav2uavcan(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_MAV2UAVCAN >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_mav2uavcan_t packet_in = {
        { 963497464, 963497465, 963497466, 963497467 },53,{ 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183 }
    };
    mavlink_uat_mav2uavcan_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.valid_len = packet_in.valid_len;
        
        mav_array_memcpy(packet1.device_id, packet_in.device_id, sizeof(uint32_t)*4);
        mav_array_memcpy(packet1.buf, packet_in.buf, sizeof(uint8_t)*64);
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_MAV2UAVCAN_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_MAV2UAVCAN_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mav2uavcan_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_mav2uavcan_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mav2uavcan_pack(system_id, component_id, &msg , packet1.device_id , packet1.valid_len , packet1.buf );
    mavlink_msg_uat_mav2uavcan_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mav2uavcan_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_id , packet1.valid_len , packet1.buf );
    mavlink_msg_uat_mav2uavcan_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_mav2uavcan_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mav2uavcan_send(MAVLINK_COMM_1 , packet1.device_id , packet1.valid_len , packet1.buf );
    mavlink_msg_uat_mav2uavcan_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_MAV2UAVCAN") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_MAV2UAVCAN) != NULL);
#endif
}

static void mavlink_test_uat_uavcan2mav(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_UAVCAN2MAV >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_uavcan2mav_t packet_in = {
        963497464,17,{ 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147 }
    };
    mavlink_uat_uavcan2mav_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.device_id = packet_in.device_id;
        packet1.valid_len = packet_in.valid_len;
        
        mav_array_memcpy(packet1.buf, packet_in.buf, sizeof(uint8_t)*64);
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_UAVCAN2MAV_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_UAVCAN2MAV_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_uavcan2mav_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_uavcan2mav_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_uavcan2mav_pack(system_id, component_id, &msg , packet1.device_id , packet1.valid_len , packet1.buf );
    mavlink_msg_uat_uavcan2mav_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_uavcan2mav_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_id , packet1.valid_len , packet1.buf );
    mavlink_msg_uat_uavcan2mav_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_uavcan2mav_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_uavcan2mav_send(MAVLINK_COMM_1 , packet1.device_id , packet1.valid_len , packet1.buf );
    mavlink_msg_uat_uavcan2mav_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_UAVCAN2MAV") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_UAVCAN2MAV) != NULL);
#endif
}

static void mavlink_test_uat_mount_control(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_MOUNT_CONTROL >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_mount_control_t packet_in = {
        963497464,963497672,963497880,963498088,129.0,157.0,185.0,213.0,18899
    };
    mavlink_uat_mount_control_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.device_id = packet_in.device_id;
        packet1.param1 = packet_in.param1;
        packet1.param2 = packet_in.param2;
        packet1.param3 = packet_in.param3;
        packet1.param4 = packet_in.param4;
        packet1.param5 = packet_in.param5;
        packet1.param6 = packet_in.param6;
        packet1.param7 = packet_in.param7;
        packet1.command = packet_in.command;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_control_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_mount_control_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_control_pack(system_id, component_id, &msg , packet1.device_id , packet1.command , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_mount_control_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_control_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_id , packet1.command , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_mount_control_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_mount_control_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_control_send(MAVLINK_COMM_1 , packet1.device_id , packet1.command , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_mount_control_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_MOUNT_CONTROL") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_MOUNT_CONTROL) != NULL);
#endif
}

static void mavlink_test_uat_mount_control_ack(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_mount_control_ack_t packet_in = {
        963497464,963497672,963497880,963498088,129.0,157.0,185.0,213.0,18899
    };
    mavlink_uat_mount_control_ack_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.device_id = packet_in.device_id;
        packet1.param1 = packet_in.param1;
        packet1.param2 = packet_in.param2;
        packet1.param3 = packet_in.param3;
        packet1.param4 = packet_in.param4;
        packet1.param5 = packet_in.param5;
        packet1.param6 = packet_in.param6;
        packet1.param7 = packet_in.param7;
        packet1.command = packet_in.command;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_control_ack_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_mount_control_ack_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_control_ack_pack(system_id, component_id, &msg , packet1.device_id , packet1.command , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_mount_control_ack_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_control_ack_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_id , packet1.command , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_mount_control_ack_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_mount_control_ack_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_control_ack_send(MAVLINK_COMM_1 , packet1.device_id , packet1.command , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_mount_control_ack_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_MOUNT_CONTROL_ACK") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_MOUNT_CONTROL_ACK) != NULL);
#endif
}

static void mavlink_test_uat_mount_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_MOUNT_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_mount_status_t packet_in = {
        963497464,17443,17547,17651,163
    };
    mavlink_uat_mount_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.device_id = packet_in.device_id;
        packet1.pitch = packet_in.pitch;
        packet1.roll = packet_in.roll;
        packet1.yaw = packet_in.yaw;
        packet1.mount_mode = packet_in.mount_mode;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_MOUNT_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_MOUNT_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_mount_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_status_pack(system_id, component_id, &msg , packet1.device_id , packet1.pitch , packet1.roll , packet1.yaw , packet1.mount_mode );
    mavlink_msg_uat_mount_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_id , packet1.pitch , packet1.roll , packet1.yaw , packet1.mount_mode );
    mavlink_msg_uat_mount_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_mount_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_mount_status_send(MAVLINK_COMM_1 , packet1.device_id , packet1.pitch , packet1.roll , packet1.yaw , packet1.mount_mode );
    mavlink_msg_uat_mount_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_MOUNT_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_MOUNT_STATUS) != NULL);
#endif
}

static void mavlink_test_uat_recognize_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_recognize_status_t packet_in = {
        963497464,45.0,73.0,101.0,129.0,157.0,77,144
    };
    mavlink_uat_recognize_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.device_id = packet_in.device_id;
        packet1.rec_confidence = packet_in.rec_confidence;
        packet1.rectangle_x1 = packet_in.rectangle_x1;
        packet1.rectangle_y1 = packet_in.rectangle_y1;
        packet1.rectangle_x2 = packet_in.rectangle_x2;
        packet1.rectangle_y2 = packet_in.rectangle_y2;
        packet1.target_id = packet_in.target_id;
        packet1.rec_type = packet_in.rec_type;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_recognize_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_recognize_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_recognize_status_pack(system_id, component_id, &msg , packet1.device_id , packet1.target_id , packet1.rec_type , packet1.rec_confidence , packet1.rectangle_x1 , packet1.rectangle_y1 , packet1.rectangle_x2 , packet1.rectangle_y2 );
    mavlink_msg_uat_recognize_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_recognize_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_id , packet1.target_id , packet1.rec_type , packet1.rec_confidence , packet1.rectangle_x1 , packet1.rectangle_y1 , packet1.rectangle_x2 , packet1.rectangle_y2 );
    mavlink_msg_uat_recognize_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_recognize_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_recognize_status_send(MAVLINK_COMM_1 , packet1.device_id , packet1.target_id , packet1.rec_type , packet1.rec_confidence , packet1.rectangle_x1 , packet1.rectangle_y1 , packet1.rectangle_x2 , packet1.rectangle_y2 );
    mavlink_msg_uat_recognize_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_RECOGNIZE_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_RECOGNIZE_STATUS) != NULL);
#endif
}

static void mavlink_test_uat_track_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_TRACK_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_track_status_t packet_in = {
        963497464,45.0,73.0,101.0,129.0,157.0,963498712,963498920,18899,235,46,113,180
    };
    mavlink_uat_track_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.device_id = packet_in.device_id;
        packet1.rec_confidence = packet_in.rec_confidence;
        packet1.rectangle_x1 = packet_in.rectangle_x1;
        packet1.rectangle_y1 = packet_in.rectangle_y1;
        packet1.rectangle_x2 = packet_in.rectangle_x2;
        packet1.rectangle_y2 = packet_in.rectangle_y2;
        packet1.latitude = packet_in.latitude;
        packet1.longitude = packet_in.longitude;
        packet1.alt = packet_in.alt;
        packet1.target_id = packet_in.target_id;
        packet1.track_state = packet_in.track_state;
        packet1.track_source = packet_in.track_source;
        packet1.rec_type = packet_in.rec_type;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_TRACK_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_TRACK_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_track_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_track_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_track_status_pack(system_id, component_id, &msg , packet1.device_id , packet1.target_id , packet1.track_state , packet1.track_source , packet1.rec_type , packet1.rec_confidence , packet1.rectangle_x1 , packet1.rectangle_y1 , packet1.rectangle_x2 , packet1.rectangle_y2 , packet1.latitude , packet1.longitude , packet1.alt );
    mavlink_msg_uat_track_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_track_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_id , packet1.target_id , packet1.track_state , packet1.track_source , packet1.rec_type , packet1.rec_confidence , packet1.rectangle_x1 , packet1.rectangle_y1 , packet1.rectangle_x2 , packet1.rectangle_y2 , packet1.latitude , packet1.longitude , packet1.alt );
    mavlink_msg_uat_track_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_track_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_track_status_send(MAVLINK_COMM_1 , packet1.device_id , packet1.target_id , packet1.track_state , packet1.track_source , packet1.rec_type , packet1.rec_confidence , packet1.rectangle_x1 , packet1.rectangle_y1 , packet1.rectangle_x2 , packet1.rectangle_y2 , packet1.latitude , packet1.longitude , packet1.alt );
    mavlink_msg_uat_track_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_TRACK_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_TRACK_STATUS) != NULL);
#endif
}

static void mavlink_test_uat_distance_sensor(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_distance_sensor_t packet_in = {
        { 17235, 17236, 17237, 17238, 17239, 17240, 17241, 17242 },{ 18067, 18068 },65,132
    };
    mavlink_uat_distance_sensor_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.bitmask_hor = packet_in.bitmask_hor;
        packet1.bitmask_ver = packet_in.bitmask_ver;
        
        mav_array_memcpy(packet1.dis_hor, packet_in.dis_hor, sizeof(uint16_t)*8);
        mav_array_memcpy(packet1.dis_ver, packet_in.dis_ver, sizeof(uint16_t)*2);
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_distance_sensor_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_distance_sensor_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_distance_sensor_pack(system_id, component_id, &msg , packet1.bitmask_hor , packet1.dis_hor , packet1.bitmask_ver , packet1.dis_ver );
    mavlink_msg_uat_distance_sensor_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_distance_sensor_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.bitmask_hor , packet1.dis_hor , packet1.bitmask_ver , packet1.dis_ver );
    mavlink_msg_uat_distance_sensor_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_distance_sensor_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_distance_sensor_send(MAVLINK_COMM_1 , packet1.bitmask_hor , packet1.dis_hor , packet1.bitmask_ver , packet1.dis_ver );
    mavlink_msg_uat_distance_sensor_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_DISTANCE_SENSOR") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_DISTANCE_SENSOR) != NULL);
#endif
}

static void mavlink_test_uat_apriltag_sensor(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_apriltag_sensor_t packet_in = {
        17235,17339,17443,17547,17651,163,230
    };
    mavlink_uat_apriltag_sensor_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.theta_x = packet_in.theta_x;
        packet1.theta_y = packet_in.theta_y;
        packet1.dis_x = packet_in.dis_x;
        packet1.dis_y = packet_in.dis_y;
        packet1.offset_yaw = packet_in.offset_yaw;
        packet1.sensor_type = packet_in.sensor_type;
        packet1.dis_vaild = packet_in.dis_vaild;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_apriltag_sensor_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_apriltag_sensor_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_apriltag_sensor_pack(system_id, component_id, &msg , packet1.sensor_type , packet1.theta_x , packet1.theta_y , packet1.dis_vaild , packet1.dis_x , packet1.dis_y , packet1.offset_yaw );
    mavlink_msg_uat_apriltag_sensor_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_apriltag_sensor_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.sensor_type , packet1.theta_x , packet1.theta_y , packet1.dis_vaild , packet1.dis_x , packet1.dis_y , packet1.offset_yaw );
    mavlink_msg_uat_apriltag_sensor_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_apriltag_sensor_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_apriltag_sensor_send(MAVLINK_COMM_1 , packet1.sensor_type , packet1.theta_x , packet1.theta_y , packet1.dis_vaild , packet1.dis_x , packet1.dis_y , packet1.offset_yaw );
    mavlink_msg_uat_apriltag_sensor_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_APRILTAG_SENSOR") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_APRILTAG_SENSOR) != NULL);
#endif
}

static void mavlink_test_uat_common_control(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_COMMON_CONTROL >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_common_control_t packet_in = {
        963497464,963497672,963497880,963498088,129.0,157.0,185.0,213.0,18899
    };
    mavlink_uat_common_control_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.device_id = packet_in.device_id;
        packet1.param1 = packet_in.param1;
        packet1.param2 = packet_in.param2;
        packet1.param3 = packet_in.param3;
        packet1.param4 = packet_in.param4;
        packet1.param5 = packet_in.param5;
        packet1.param6 = packet_in.param6;
        packet1.param7 = packet_in.param7;
        packet1.command = packet_in.command;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_COMMON_CONTROL_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_COMMON_CONTROL_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_common_control_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_common_control_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_common_control_pack(system_id, component_id, &msg , packet1.device_id , packet1.command , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_common_control_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_common_control_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_id , packet1.command , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_common_control_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_common_control_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_common_control_send(MAVLINK_COMM_1 , packet1.device_id , packet1.command , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_common_control_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_COMMON_CONTROL") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_COMMON_CONTROL) != NULL);
#endif
}

static void mavlink_test_uat_offboard_state(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_OFFBOARD_STATE >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_offboard_state_t packet_in = {
        17235,139
    };
    mavlink_uat_offboard_state_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.cpuload = packet_in.cpuload;
        packet1.temperature = packet_in.temperature;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_OFFBOARD_STATE_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_offboard_state_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_offboard_state_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_offboard_state_pack(system_id, component_id, &msg , packet1.temperature , packet1.cpuload );
    mavlink_msg_uat_offboard_state_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_offboard_state_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.temperature , packet1.cpuload );
    mavlink_msg_uat_offboard_state_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_offboard_state_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_offboard_state_send(MAVLINK_COMM_1 , packet1.temperature , packet1.cpuload );
    mavlink_msg_uat_offboard_state_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_OFFBOARD_STATE") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_OFFBOARD_STATE) != NULL);
#endif
}

static void mavlink_test_uat_breakpoint_record(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_breakpoint_record_t packet_in = {
        963497464,963497672,17651,17755,17859,17963,18067
    };
    mavlink_uat_breakpoint_record_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.breakpoint_lat = packet_in.breakpoint_lat;
        packet1.breakpoint_lon = packet_in.breakpoint_lon;
        packet1.breakpoint_alt = packet_in.breakpoint_alt;
        packet1.mission_index = packet_in.mission_index;
        packet1.reserve1 = packet_in.reserve1;
        packet1.reserve2 = packet_in.reserve2;
        packet1.reserve3 = packet_in.reserve3;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_breakpoint_record_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_breakpoint_record_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_breakpoint_record_pack(system_id, component_id, &msg , packet1.breakpoint_lat , packet1.breakpoint_lon , packet1.breakpoint_alt , packet1.mission_index , packet1.reserve1 , packet1.reserve2 , packet1.reserve3 );
    mavlink_msg_uat_breakpoint_record_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_breakpoint_record_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.breakpoint_lat , packet1.breakpoint_lon , packet1.breakpoint_alt , packet1.mission_index , packet1.reserve1 , packet1.reserve2 , packet1.reserve3 );
    mavlink_msg_uat_breakpoint_record_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_breakpoint_record_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_breakpoint_record_send(MAVLINK_COMM_1 , packet1.breakpoint_lat , packet1.breakpoint_lon , packet1.breakpoint_alt , packet1.mission_index , packet1.reserve1 , packet1.reserve2 , packet1.reserve3 );
    mavlink_msg_uat_breakpoint_record_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_BREAKPOINT_RECORD") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_BREAKPOINT_RECORD) != NULL);
#endif
}

static void mavlink_test_uat_camera_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_CAMERA_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_camera_status_t packet_in = {
        963497464,963497672,17651,17755,17859,175,242,53,120
    };
    mavlink_uat_camera_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.target_lon_deg_1e7 = packet_in.target_lon_deg_1e7;
        packet1.target_lat_deg_1e7 = packet_in.target_lat_deg_1e7;
        packet1.visible_zoom = packet_in.visible_zoom;
        packet1.ir_zoom = packet_in.ir_zoom;
        packet1.laser_distance = packet_in.laser_distance;
        packet1.visible_state = packet_in.visible_state;
        packet1.ir_state = packet_in.ir_state;
        packet1.laser_state = packet_in.laser_state;
        packet1.camera_state = packet_in.camera_state;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_CAMERA_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_CAMERA_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_camera_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_camera_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_camera_status_pack(system_id, component_id, &msg , packet1.visible_state , packet1.ir_state , packet1.laser_state , packet1.visible_zoom , packet1.ir_zoom , packet1.laser_distance , packet1.camera_state , packet1.target_lon_deg_1e7 , packet1.target_lat_deg_1e7 );
    mavlink_msg_uat_camera_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_camera_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.visible_state , packet1.ir_state , packet1.laser_state , packet1.visible_zoom , packet1.ir_zoom , packet1.laser_distance , packet1.camera_state , packet1.target_lon_deg_1e7 , packet1.target_lat_deg_1e7 );
    mavlink_msg_uat_camera_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_camera_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_camera_status_send(MAVLINK_COMM_1 , packet1.visible_state , packet1.ir_state , packet1.laser_state , packet1.visible_zoom , packet1.ir_zoom , packet1.laser_distance , packet1.camera_state , packet1.target_lon_deg_1e7 , packet1.target_lat_deg_1e7 );
    mavlink_msg_uat_camera_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_CAMERA_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_CAMERA_STATUS) != NULL);
#endif
}

static void mavlink_test_uat_gauss(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_GAUSS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_gauss_t packet_in = {
        963497464,963497672,963497880,963498088,53,120,187
    };
    mavlink_uat_gauss_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.vehilce_x = packet_in.vehilce_x;
        packet1.vehilce_y = packet_in.vehilce_y;
        packet1.target_x = packet_in.target_x;
        packet1.target_y = packet_in.target_y;
        packet1.bitmask_hor = packet_in.bitmask_hor;
        packet1.vehicle_deg6_zoom = packet_in.vehicle_deg6_zoom;
        packet1.target_deg6_zoom = packet_in.target_deg6_zoom;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_GAUSS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_GAUSS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_gauss_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_gauss_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_gauss_pack(system_id, component_id, &msg , packet1.bitmask_hor , packet1.vehicle_deg6_zoom , packet1.vehilce_x , packet1.vehilce_y , packet1.target_deg6_zoom , packet1.target_x , packet1.target_y );
    mavlink_msg_uat_gauss_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_gauss_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.bitmask_hor , packet1.vehicle_deg6_zoom , packet1.vehilce_x , packet1.vehilce_y , packet1.target_deg6_zoom , packet1.target_x , packet1.target_y );
    mavlink_msg_uat_gauss_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_gauss_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_gauss_send(MAVLINK_COMM_1 , packet1.bitmask_hor , packet1.vehicle_deg6_zoom , packet1.vehilce_x , packet1.vehilce_y , packet1.target_deg6_zoom , packet1.target_x , packet1.target_y );
    mavlink_msg_uat_gauss_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_GAUSS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_GAUSS) != NULL);
#endif
}

static void mavlink_test_uat_common_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_COMMON_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_common_status_t packet_in = {
        963497464,963497672,963497880,963498088,129.0,157.0,185.0,213.0,18899
    };
    mavlink_uat_common_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.device_id = packet_in.device_id;
        packet1.param1 = packet_in.param1;
        packet1.param2 = packet_in.param2;
        packet1.param3 = packet_in.param3;
        packet1.param4 = packet_in.param4;
        packet1.param5 = packet_in.param5;
        packet1.param6 = packet_in.param6;
        packet1.param7 = packet_in.param7;
        packet1.type = packet_in.type;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_COMMON_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_COMMON_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_common_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_common_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_common_status_pack(system_id, component_id, &msg , packet1.device_id , packet1.type , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_common_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_common_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_id , packet1.type , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_common_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_common_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_common_status_send(MAVLINK_COMM_1 , packet1.device_id , packet1.type , packet1.param1 , packet1.param2 , packet1.param3 , packet1.param4 , packet1.param5 , packet1.param6 , packet1.param7 );
    mavlink_msg_uat_common_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_COMMON_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_COMMON_STATUS) != NULL);
#endif
}

static void mavlink_test_uat_battery_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_BATTERY_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_battery_status_t packet_in = {
        963497464,963497672,17651,17755,17859,17963,{ 18067, 18068, 18069, 18070, 18071, 18072, 18073, 18074, 18075, 18076, 18077, 18078, 18079, 18080 },137,204,15
    };
    mavlink_uat_battery_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.device_id = packet_in.device_id;
        packet1.time_remaining = packet_in.time_remaining;
        packet1.state = packet_in.state;
        packet1.voltage_battery = packet_in.voltage_battery;
        packet1.current_battery = packet_in.current_battery;
        packet1.cycle_count = packet_in.cycle_count;
        packet1.health = packet_in.health;
        packet1.battery_remaining = packet_in.battery_remaining;
        packet1.temperature = packet_in.temperature;
        
        mav_array_memcpy(packet1.voltages, packet_in.voltages, sizeof(uint16_t)*14);
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_BATTERY_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_BATTERY_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_battery_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_battery_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_battery_status_pack(system_id, component_id, &msg , packet1.device_id , packet1.state , packet1.health , packet1.voltage_battery , packet1.current_battery , packet1.battery_remaining , packet1.time_remaining , packet1.temperature , packet1.cycle_count , packet1.voltages );
    mavlink_msg_uat_battery_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_battery_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_id , packet1.state , packet1.health , packet1.voltage_battery , packet1.current_battery , packet1.battery_remaining , packet1.time_remaining , packet1.temperature , packet1.cycle_count , packet1.voltages );
    mavlink_msg_uat_battery_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_battery_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_battery_status_send(MAVLINK_COMM_1 , packet1.device_id , packet1.state , packet1.health , packet1.voltage_battery , packet1.current_battery , packet1.battery_remaining , packet1.time_remaining , packet1.temperature , packet1.cycle_count , packet1.voltages );
    mavlink_msg_uat_battery_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_BATTERY_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_BATTERY_STATUS) != NULL);
#endif
}

static void mavlink_test_uat_sys_status(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_SYS_STATUS >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_sys_status_t packet_in = {
        93372036854775807ULL,93372036854776311ULL,93372036854776815ULL,93372036854777319ULL
    };
    mavlink_uat_sys_status_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.event_code1 = packet_in.event_code1;
        packet1.event_code2 = packet_in.event_code2;
        packet1.event_code3 = packet_in.event_code3;
        packet1.event_code4 = packet_in.event_code4;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_SYS_STATUS_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_SYS_STATUS_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_sys_status_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_sys_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_sys_status_pack(system_id, component_id, &msg , packet1.event_code1 , packet1.event_code2 , packet1.event_code3 , packet1.event_code4 );
    mavlink_msg_uat_sys_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_sys_status_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.event_code1 , packet1.event_code2 , packet1.event_code3 , packet1.event_code4 );
    mavlink_msg_uat_sys_status_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_sys_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_sys_status_send(MAVLINK_COMM_1 , packet1.event_code1 , packet1.event_code2 , packet1.event_code3 , packet1.event_code4 );
    mavlink_msg_uat_sys_status_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_SYS_STATUS") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_SYS_STATUS) != NULL);
#endif
}

static void mavlink_test_uat_upgrade_frame(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_UPGRADE_FRAME >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_upgrade_frame_t packet_in = {
        963497464,963497672,29,{ 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159 }
    };
    mavlink_uat_upgrade_frame_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.gcs_security_key = packet_in.gcs_security_key;
        packet1.device_security_key = packet_in.device_security_key;
        packet1.vaild_len = packet_in.vaild_len;
        
        mav_array_memcpy(packet1.buffer, packet_in.buffer, sizeof(uint8_t)*64);
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_UPGRADE_FRAME_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_upgrade_frame_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_upgrade_frame_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_upgrade_frame_pack(system_id, component_id, &msg , packet1.gcs_security_key , packet1.device_security_key , packet1.vaild_len , packet1.buffer );
    mavlink_msg_uat_upgrade_frame_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_upgrade_frame_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.gcs_security_key , packet1.device_security_key , packet1.vaild_len , packet1.buffer );
    mavlink_msg_uat_upgrade_frame_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_upgrade_frame_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_upgrade_frame_send(MAVLINK_COMM_1 , packet1.gcs_security_key , packet1.device_security_key , packet1.vaild_len , packet1.buffer );
    mavlink_msg_uat_upgrade_frame_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_UPGRADE_FRAME") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_UPGRADE_FRAME) != NULL);
#endif
}

static void mavlink_test_uat_rostest(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_ROSTEST >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_rostest_t packet_in = {
        5
    };
    mavlink_uat_rostest_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.cmd = packet_in.cmd;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_ROSTEST_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_ROSTEST_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_rostest_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_rostest_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_rostest_pack(system_id, component_id, &msg , packet1.cmd );
    mavlink_msg_uat_rostest_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_rostest_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.cmd );
    mavlink_msg_uat_rostest_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_rostest_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_rostest_send(MAVLINK_COMM_1 , packet1.cmd );
    mavlink_msg_uat_rostest_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_ROSTEST") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_ROSTEST) != NULL);
#endif
}

static void mavlink_test_uat_upgrade_cmd(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_UPGRADE_CMD >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_upgrade_cmd_t packet_in = {
        963497464,963497672,963497880,41
    };
    mavlink_uat_upgrade_cmd_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.gcs_security_key = packet_in.gcs_security_key;
        packet1.device_security_key = packet_in.device_security_key;
        packet1.value = packet_in.value;
        packet1.cmd_type = packet_in.cmd_type;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_UPGRADE_CMD_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_UPGRADE_CMD_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_upgrade_cmd_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_upgrade_cmd_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_upgrade_cmd_pack(system_id, component_id, &msg , packet1.gcs_security_key , packet1.device_security_key , packet1.cmd_type , packet1.value );
    mavlink_msg_uat_upgrade_cmd_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_upgrade_cmd_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.gcs_security_key , packet1.device_security_key , packet1.cmd_type , packet1.value );
    mavlink_msg_uat_upgrade_cmd_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_upgrade_cmd_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_upgrade_cmd_send(MAVLINK_COMM_1 , packet1.gcs_security_key , packet1.device_security_key , packet1.cmd_type , packet1.value );
    mavlink_msg_uat_upgrade_cmd_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_UPGRADE_CMD") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_UPGRADE_CMD) != NULL);
#endif
}

static void mavlink_test_uat_peripheral_version(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_peripheral_version_t packet_in = {
        963497464,963497672,963497880,963498088,963498296,{ 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82 }
    };
    mavlink_uat_peripheral_version_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.device_type = packet_in.device_type;
        packet1.device_id = packet_in.device_id;
        packet1.firmware_version = packet_in.firmware_version;
        packet1.firmware_git_hash = packet_in.firmware_git_hash;
        packet1.hardware_version = packet_in.hardware_version;
        
        mav_array_memcpy(packet1.uid, packet_in.uid, sizeof(uint8_t)*18);
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_peripheral_version_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_peripheral_version_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_peripheral_version_pack(system_id, component_id, &msg , packet1.device_type , packet1.device_id , packet1.firmware_version , packet1.firmware_git_hash , packet1.hardware_version , packet1.uid );
    mavlink_msg_uat_peripheral_version_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_peripheral_version_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.device_type , packet1.device_id , packet1.firmware_version , packet1.firmware_git_hash , packet1.hardware_version , packet1.uid );
    mavlink_msg_uat_peripheral_version_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_peripheral_version_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_peripheral_version_send(MAVLINK_COMM_1 , packet1.device_type , packet1.device_id , packet1.firmware_version , packet1.firmware_git_hash , packet1.hardware_version , packet1.uid );
    mavlink_msg_uat_peripheral_version_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_PERIPHERAL_VERSION") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_PERIPHERAL_VERSION) != NULL);
#endif
}

static void mavlink_test_uat_apriltag_hil(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_UAT_APRILTAG_HIL >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_uat_apriltag_hil_t packet_in = {
        17.0,45.0,73.0,101.0,129.0,157.0
    };
    mavlink_uat_apriltag_hil_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.position_x = packet_in.position_x;
        packet1.position_y = packet_in.position_y;
        packet1.position_z = packet_in.position_z;
        packet1.roll = packet_in.roll;
        packet1.pitch = packet_in.pitch;
        packet1.yaw = packet_in.yaw;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_UAT_APRILTAG_HIL_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_UAT_APRILTAG_HIL_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_apriltag_hil_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_uat_apriltag_hil_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_apriltag_hil_pack(system_id, component_id, &msg , packet1.position_x , packet1.position_y , packet1.position_z , packet1.roll , packet1.pitch , packet1.yaw );
    mavlink_msg_uat_apriltag_hil_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_apriltag_hil_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.position_x , packet1.position_y , packet1.position_z , packet1.roll , packet1.pitch , packet1.yaw );
    mavlink_msg_uat_apriltag_hil_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_uat_apriltag_hil_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_uat_apriltag_hil_send(MAVLINK_COMM_1 , packet1.position_x , packet1.position_y , packet1.position_z , packet1.roll , packet1.pitch , packet1.yaw );
    mavlink_msg_uat_apriltag_hil_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("UAT_APRILTAG_HIL") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_UAT_APRILTAG_HIL) != NULL);
#endif
}

static void mavlink_test_sky_hangar_periphery_info(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
    mavlink_status_t *status = mavlink_get_channel_status(MAVLINK_COMM_0);
        if ((status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) && MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO >= 256) {
            return;
        }
#endif
    mavlink_message_t msg;
        uint8_t buffer[MAVLINK_MAX_PACKET_LEN];
        uint16_t i;
    mavlink_sky_hangar_periphery_info_t packet_in = {
        17.0,45.0,73.0,101.0,129.0,157.0,185.0,213.0,241.0,269.0
    };
    mavlink_sky_hangar_periphery_info_t packet1, packet2;
        memset(&packet1, 0, sizeof(packet1));
        packet1.rainfall = packet_in.rainfall;
        packet1.wind_speed = packet_in.wind_speed;
        packet1.wind_direction = packet_in.wind_direction;
        packet1.uv_intensity = packet_in.uv_intensity;
        packet1.light_intensity = packet_in.light_intensity;
        packet1.outdoor_temperature = packet_in.outdoor_temperature;
        packet1.indoor_temperature = packet_in.indoor_temperature;
        packet1.indoor_humidity = packet_in.indoor_humidity;
        packet1.outdoor_humidity = packet_in.outdoor_humidity;
        packet1.pressure = packet_in.pressure;
        
        
#ifdef MAVLINK_STATUS_FLAG_OUT_MAVLINK1
        if (status->flags & MAVLINK_STATUS_FLAG_OUT_MAVLINK1) {
           // cope with extensions
           memset(MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_MIN_LEN + (char *)&packet1, 0, sizeof(packet1)-MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO_MIN_LEN);
        }
#endif
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_sky_hangar_periphery_info_encode(system_id, component_id, &msg, &packet1);
    mavlink_msg_sky_hangar_periphery_info_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_sky_hangar_periphery_info_pack(system_id, component_id, &msg , packet1.rainfall , packet1.wind_speed , packet1.wind_direction , packet1.uv_intensity , packet1.light_intensity , packet1.outdoor_temperature , packet1.indoor_temperature , packet1.indoor_humidity , packet1.outdoor_humidity , packet1.pressure );
    mavlink_msg_sky_hangar_periphery_info_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_sky_hangar_periphery_info_pack_chan(system_id, component_id, MAVLINK_COMM_0, &msg , packet1.rainfall , packet1.wind_speed , packet1.wind_direction , packet1.uv_intensity , packet1.light_intensity , packet1.outdoor_temperature , packet1.indoor_temperature , packet1.indoor_humidity , packet1.outdoor_humidity , packet1.pressure );
    mavlink_msg_sky_hangar_periphery_info_decode(&msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

        memset(&packet2, 0, sizeof(packet2));
        mavlink_msg_to_send_buffer(buffer, &msg);
        for (i=0; i<mavlink_msg_get_send_buffer_length(&msg); i++) {
            comm_send_ch(MAVLINK_COMM_0, buffer[i]);
        }
    mavlink_msg_sky_hangar_periphery_info_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);
        
        memset(&packet2, 0, sizeof(packet2));
    mavlink_msg_sky_hangar_periphery_info_send(MAVLINK_COMM_1 , packet1.rainfall , packet1.wind_speed , packet1.wind_direction , packet1.uv_intensity , packet1.light_intensity , packet1.outdoor_temperature , packet1.indoor_temperature , packet1.indoor_humidity , packet1.outdoor_humidity , packet1.pressure );
    mavlink_msg_sky_hangar_periphery_info_decode(last_msg, &packet2);
        MAVLINK_ASSERT(memcmp(&packet1, &packet2, sizeof(packet1)) == 0);

#ifdef MAVLINK_HAVE_GET_MESSAGE_INFO
    MAVLINK_ASSERT(mavlink_get_message_info_by_name("SKY_HANGAR_PERIPHERY_INFO") != NULL);
    MAVLINK_ASSERT(mavlink_get_message_info_by_id(MAVLINK_MSG_ID_SKY_HANGAR_PERIPHERY_INFO) != NULL);
#endif
}

static void mavlink_test_standard(uint8_t system_id, uint8_t component_id, mavlink_message_t *last_msg)
{
    mavlink_test_uat_mav2uavcan(system_id, component_id, last_msg);
    mavlink_test_uat_uavcan2mav(system_id, component_id, last_msg);
    mavlink_test_uat_mount_control(system_id, component_id, last_msg);
    mavlink_test_uat_mount_control_ack(system_id, component_id, last_msg);
    mavlink_test_uat_mount_status(system_id, component_id, last_msg);
    mavlink_test_uat_recognize_status(system_id, component_id, last_msg);
    mavlink_test_uat_track_status(system_id, component_id, last_msg);
    mavlink_test_uat_distance_sensor(system_id, component_id, last_msg);
    mavlink_test_uat_apriltag_sensor(system_id, component_id, last_msg);
    mavlink_test_uat_common_control(system_id, component_id, last_msg);
    mavlink_test_uat_offboard_state(system_id, component_id, last_msg);
    mavlink_test_uat_breakpoint_record(system_id, component_id, last_msg);
    mavlink_test_uat_camera_status(system_id, component_id, last_msg);
    mavlink_test_uat_gauss(system_id, component_id, last_msg);
    mavlink_test_uat_common_status(system_id, component_id, last_msg);
    mavlink_test_uat_battery_status(system_id, component_id, last_msg);
    mavlink_test_uat_sys_status(system_id, component_id, last_msg);
    mavlink_test_uat_upgrade_frame(system_id, component_id, last_msg);
    mavlink_test_uat_rostest(system_id, component_id, last_msg);
    mavlink_test_uat_upgrade_cmd(system_id, component_id, last_msg);
    mavlink_test_uat_peripheral_version(system_id, component_id, last_msg);
    mavlink_test_uat_apriltag_hil(system_id, component_id, last_msg);
    mavlink_test_sky_hangar_periphery_info(system_id, component_id, last_msg);
}

#ifdef __cplusplus
}
#endif // __cplusplus
#endif // STANDARD_TESTSUITE_H
