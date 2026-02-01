/** @file
 *	@brief MAVLink comm testsuite protocol generated from standard.xml
 *	@see http://mavlink.org
 */

#pragma once

#include <gtest/gtest.h>
#include "standard.hpp"

#ifdef TEST_INTEROP
using namespace mavlink;
#undef MAVLINK_HELPER
#include "mavlink.h"
#endif


TEST(standard, UAT_MAV2UAVCAN)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_MAV2UAVCAN packet_in{};
    packet_in.device_id = {{ 963497464, 963497465, 963497466, 963497467 }};
    packet_in.valid_len = 53;
    packet_in.buf = {{ 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183 }};

    mavlink::standard::msg::UAT_MAV2UAVCAN packet1{};
    mavlink::standard::msg::UAT_MAV2UAVCAN packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.valid_len, packet2.valid_len);
    EXPECT_EQ(packet1.buf, packet2.buf);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_MAV2UAVCAN)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_mav2uavcan_t packet_c {
         { 963497464, 963497465, 963497466, 963497467 }, 53, { 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183 }
    };

    mavlink::standard::msg::UAT_MAV2UAVCAN packet_in{};
    packet_in.device_id = {{ 963497464, 963497465, 963497466, 963497467 }};
    packet_in.valid_len = 53;
    packet_in.buf = {{ 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183 }};

    mavlink::standard::msg::UAT_MAV2UAVCAN packet2{};

    mavlink_msg_uat_mav2uavcan_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.valid_len, packet2.valid_len);
    EXPECT_EQ(packet_in.buf, packet2.buf);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_UAVCAN2MAV)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_UAVCAN2MAV packet_in{};
    packet_in.device_id = 963497464;
    packet_in.valid_len = 17;
    packet_in.buf = {{ 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147 }};

    mavlink::standard::msg::UAT_UAVCAN2MAV packet1{};
    mavlink::standard::msg::UAT_UAVCAN2MAV packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.valid_len, packet2.valid_len);
    EXPECT_EQ(packet1.buf, packet2.buf);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_UAVCAN2MAV)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_uavcan2mav_t packet_c {
         963497464, 17, { 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147 }
    };

    mavlink::standard::msg::UAT_UAVCAN2MAV packet_in{};
    packet_in.device_id = 963497464;
    packet_in.valid_len = 17;
    packet_in.buf = {{ 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147 }};

    mavlink::standard::msg::UAT_UAVCAN2MAV packet2{};

    mavlink_msg_uat_uavcan2mav_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.valid_len, packet2.valid_len);
    EXPECT_EQ(packet_in.buf, packet2.buf);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_MOUNT_CONTROL)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_MOUNT_CONTROL packet_in{};
    packet_in.device_id = 963497464;
    packet_in.command = 18899;
    packet_in.param1 = 963497672;
    packet_in.param2 = 963497880;
    packet_in.param3 = 963498088;
    packet_in.param4 = 129.0;
    packet_in.param5 = 157.0;
    packet_in.param6 = 185.0;
    packet_in.param7 = 213.0;

    mavlink::standard::msg::UAT_MOUNT_CONTROL packet1{};
    mavlink::standard::msg::UAT_MOUNT_CONTROL packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.command, packet2.command);
    EXPECT_EQ(packet1.param1, packet2.param1);
    EXPECT_EQ(packet1.param2, packet2.param2);
    EXPECT_EQ(packet1.param3, packet2.param3);
    EXPECT_EQ(packet1.param4, packet2.param4);
    EXPECT_EQ(packet1.param5, packet2.param5);
    EXPECT_EQ(packet1.param6, packet2.param6);
    EXPECT_EQ(packet1.param7, packet2.param7);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_MOUNT_CONTROL)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_mount_control_t packet_c {
         963497464, 963497672, 963497880, 963498088, 129.0, 157.0, 185.0, 213.0, 18899
    };

    mavlink::standard::msg::UAT_MOUNT_CONTROL packet_in{};
    packet_in.device_id = 963497464;
    packet_in.command = 18899;
    packet_in.param1 = 963497672;
    packet_in.param2 = 963497880;
    packet_in.param3 = 963498088;
    packet_in.param4 = 129.0;
    packet_in.param5 = 157.0;
    packet_in.param6 = 185.0;
    packet_in.param7 = 213.0;

    mavlink::standard::msg::UAT_MOUNT_CONTROL packet2{};

    mavlink_msg_uat_mount_control_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.command, packet2.command);
    EXPECT_EQ(packet_in.param1, packet2.param1);
    EXPECT_EQ(packet_in.param2, packet2.param2);
    EXPECT_EQ(packet_in.param3, packet2.param3);
    EXPECT_EQ(packet_in.param4, packet2.param4);
    EXPECT_EQ(packet_in.param5, packet2.param5);
    EXPECT_EQ(packet_in.param6, packet2.param6);
    EXPECT_EQ(packet_in.param7, packet2.param7);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_MOUNT_CONTROL_ACK)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_MOUNT_CONTROL_ACK packet_in{};
    packet_in.device_id = 963497464;
    packet_in.command = 18899;
    packet_in.param1 = 963497672;
    packet_in.param2 = 963497880;
    packet_in.param3 = 963498088;
    packet_in.param4 = 129.0;
    packet_in.param5 = 157.0;
    packet_in.param6 = 185.0;
    packet_in.param7 = 213.0;

    mavlink::standard::msg::UAT_MOUNT_CONTROL_ACK packet1{};
    mavlink::standard::msg::UAT_MOUNT_CONTROL_ACK packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.command, packet2.command);
    EXPECT_EQ(packet1.param1, packet2.param1);
    EXPECT_EQ(packet1.param2, packet2.param2);
    EXPECT_EQ(packet1.param3, packet2.param3);
    EXPECT_EQ(packet1.param4, packet2.param4);
    EXPECT_EQ(packet1.param5, packet2.param5);
    EXPECT_EQ(packet1.param6, packet2.param6);
    EXPECT_EQ(packet1.param7, packet2.param7);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_MOUNT_CONTROL_ACK)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_mount_control_ack_t packet_c {
         963497464, 963497672, 963497880, 963498088, 129.0, 157.0, 185.0, 213.0, 18899
    };

    mavlink::standard::msg::UAT_MOUNT_CONTROL_ACK packet_in{};
    packet_in.device_id = 963497464;
    packet_in.command = 18899;
    packet_in.param1 = 963497672;
    packet_in.param2 = 963497880;
    packet_in.param3 = 963498088;
    packet_in.param4 = 129.0;
    packet_in.param5 = 157.0;
    packet_in.param6 = 185.0;
    packet_in.param7 = 213.0;

    mavlink::standard::msg::UAT_MOUNT_CONTROL_ACK packet2{};

    mavlink_msg_uat_mount_control_ack_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.command, packet2.command);
    EXPECT_EQ(packet_in.param1, packet2.param1);
    EXPECT_EQ(packet_in.param2, packet2.param2);
    EXPECT_EQ(packet_in.param3, packet2.param3);
    EXPECT_EQ(packet_in.param4, packet2.param4);
    EXPECT_EQ(packet_in.param5, packet2.param5);
    EXPECT_EQ(packet_in.param6, packet2.param6);
    EXPECT_EQ(packet_in.param7, packet2.param7);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_MOUNT_STATUS)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_MOUNT_STATUS packet_in{};
    packet_in.device_id = 963497464;
    packet_in.pitch = 17443;
    packet_in.roll = 17547;
    packet_in.yaw = 17651;
    packet_in.mount_mode = 163;

    mavlink::standard::msg::UAT_MOUNT_STATUS packet1{};
    mavlink::standard::msg::UAT_MOUNT_STATUS packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.pitch, packet2.pitch);
    EXPECT_EQ(packet1.roll, packet2.roll);
    EXPECT_EQ(packet1.yaw, packet2.yaw);
    EXPECT_EQ(packet1.mount_mode, packet2.mount_mode);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_MOUNT_STATUS)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_mount_status_t packet_c {
         963497464, 17443, 17547, 17651, 163
    };

    mavlink::standard::msg::UAT_MOUNT_STATUS packet_in{};
    packet_in.device_id = 963497464;
    packet_in.pitch = 17443;
    packet_in.roll = 17547;
    packet_in.yaw = 17651;
    packet_in.mount_mode = 163;

    mavlink::standard::msg::UAT_MOUNT_STATUS packet2{};

    mavlink_msg_uat_mount_status_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.pitch, packet2.pitch);
    EXPECT_EQ(packet_in.roll, packet2.roll);
    EXPECT_EQ(packet_in.yaw, packet2.yaw);
    EXPECT_EQ(packet_in.mount_mode, packet2.mount_mode);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_RECOGNIZE_STATUS)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_RECOGNIZE_STATUS packet_in{};
    packet_in.device_id = 963497464;
    packet_in.target_id = 77;
    packet_in.rec_type = 144;
    packet_in.rec_confidence = 45.0;
    packet_in.rectangle_x1 = 73.0;
    packet_in.rectangle_y1 = 101.0;
    packet_in.rectangle_x2 = 129.0;
    packet_in.rectangle_y2 = 157.0;

    mavlink::standard::msg::UAT_RECOGNIZE_STATUS packet1{};
    mavlink::standard::msg::UAT_RECOGNIZE_STATUS packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.target_id, packet2.target_id);
    EXPECT_EQ(packet1.rec_type, packet2.rec_type);
    EXPECT_EQ(packet1.rec_confidence, packet2.rec_confidence);
    EXPECT_EQ(packet1.rectangle_x1, packet2.rectangle_x1);
    EXPECT_EQ(packet1.rectangle_y1, packet2.rectangle_y1);
    EXPECT_EQ(packet1.rectangle_x2, packet2.rectangle_x2);
    EXPECT_EQ(packet1.rectangle_y2, packet2.rectangle_y2);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_RECOGNIZE_STATUS)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_recognize_status_t packet_c {
         963497464, 45.0, 73.0, 101.0, 129.0, 157.0, 77, 144
    };

    mavlink::standard::msg::UAT_RECOGNIZE_STATUS packet_in{};
    packet_in.device_id = 963497464;
    packet_in.target_id = 77;
    packet_in.rec_type = 144;
    packet_in.rec_confidence = 45.0;
    packet_in.rectangle_x1 = 73.0;
    packet_in.rectangle_y1 = 101.0;
    packet_in.rectangle_x2 = 129.0;
    packet_in.rectangle_y2 = 157.0;

    mavlink::standard::msg::UAT_RECOGNIZE_STATUS packet2{};

    mavlink_msg_uat_recognize_status_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.target_id, packet2.target_id);
    EXPECT_EQ(packet_in.rec_type, packet2.rec_type);
    EXPECT_EQ(packet_in.rec_confidence, packet2.rec_confidence);
    EXPECT_EQ(packet_in.rectangle_x1, packet2.rectangle_x1);
    EXPECT_EQ(packet_in.rectangle_y1, packet2.rectangle_y1);
    EXPECT_EQ(packet_in.rectangle_x2, packet2.rectangle_x2);
    EXPECT_EQ(packet_in.rectangle_y2, packet2.rectangle_y2);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_TRACK_STATUS)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_TRACK_STATUS packet_in{};
    packet_in.device_id = 963497464;
    packet_in.target_id = 235;
    packet_in.track_state = 46;
    packet_in.track_source = 113;
    packet_in.rec_type = 180;
    packet_in.rec_confidence = 45.0;
    packet_in.rectangle_x1 = 73.0;
    packet_in.rectangle_y1 = 101.0;
    packet_in.rectangle_x2 = 129.0;
    packet_in.rectangle_y2 = 157.0;
    packet_in.latitude = 963498712;
    packet_in.longitude = 963498920;
    packet_in.alt = 18899;

    mavlink::standard::msg::UAT_TRACK_STATUS packet1{};
    mavlink::standard::msg::UAT_TRACK_STATUS packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.target_id, packet2.target_id);
    EXPECT_EQ(packet1.track_state, packet2.track_state);
    EXPECT_EQ(packet1.track_source, packet2.track_source);
    EXPECT_EQ(packet1.rec_type, packet2.rec_type);
    EXPECT_EQ(packet1.rec_confidence, packet2.rec_confidence);
    EXPECT_EQ(packet1.rectangle_x1, packet2.rectangle_x1);
    EXPECT_EQ(packet1.rectangle_y1, packet2.rectangle_y1);
    EXPECT_EQ(packet1.rectangle_x2, packet2.rectangle_x2);
    EXPECT_EQ(packet1.rectangle_y2, packet2.rectangle_y2);
    EXPECT_EQ(packet1.latitude, packet2.latitude);
    EXPECT_EQ(packet1.longitude, packet2.longitude);
    EXPECT_EQ(packet1.alt, packet2.alt);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_TRACK_STATUS)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_track_status_t packet_c {
         963497464, 45.0, 73.0, 101.0, 129.0, 157.0, 963498712, 963498920, 18899, 235, 46, 113, 180
    };

    mavlink::standard::msg::UAT_TRACK_STATUS packet_in{};
    packet_in.device_id = 963497464;
    packet_in.target_id = 235;
    packet_in.track_state = 46;
    packet_in.track_source = 113;
    packet_in.rec_type = 180;
    packet_in.rec_confidence = 45.0;
    packet_in.rectangle_x1 = 73.0;
    packet_in.rectangle_y1 = 101.0;
    packet_in.rectangle_x2 = 129.0;
    packet_in.rectangle_y2 = 157.0;
    packet_in.latitude = 963498712;
    packet_in.longitude = 963498920;
    packet_in.alt = 18899;

    mavlink::standard::msg::UAT_TRACK_STATUS packet2{};

    mavlink_msg_uat_track_status_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.target_id, packet2.target_id);
    EXPECT_EQ(packet_in.track_state, packet2.track_state);
    EXPECT_EQ(packet_in.track_source, packet2.track_source);
    EXPECT_EQ(packet_in.rec_type, packet2.rec_type);
    EXPECT_EQ(packet_in.rec_confidence, packet2.rec_confidence);
    EXPECT_EQ(packet_in.rectangle_x1, packet2.rectangle_x1);
    EXPECT_EQ(packet_in.rectangle_y1, packet2.rectangle_y1);
    EXPECT_EQ(packet_in.rectangle_x2, packet2.rectangle_x2);
    EXPECT_EQ(packet_in.rectangle_y2, packet2.rectangle_y2);
    EXPECT_EQ(packet_in.latitude, packet2.latitude);
    EXPECT_EQ(packet_in.longitude, packet2.longitude);
    EXPECT_EQ(packet_in.alt, packet2.alt);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_DISTANCE_SENSOR)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_DISTANCE_SENSOR packet_in{};
    packet_in.bitmask_hor = 65;
    packet_in.dis_hor = {{ 17235, 17236, 17237, 17238, 17239, 17240, 17241, 17242 }};
    packet_in.bitmask_ver = 132;
    packet_in.dis_ver = {{ 18067, 18068 }};

    mavlink::standard::msg::UAT_DISTANCE_SENSOR packet1{};
    mavlink::standard::msg::UAT_DISTANCE_SENSOR packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.bitmask_hor, packet2.bitmask_hor);
    EXPECT_EQ(packet1.dis_hor, packet2.dis_hor);
    EXPECT_EQ(packet1.bitmask_ver, packet2.bitmask_ver);
    EXPECT_EQ(packet1.dis_ver, packet2.dis_ver);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_DISTANCE_SENSOR)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_distance_sensor_t packet_c {
         { 17235, 17236, 17237, 17238, 17239, 17240, 17241, 17242 }, { 18067, 18068 }, 65, 132
    };

    mavlink::standard::msg::UAT_DISTANCE_SENSOR packet_in{};
    packet_in.bitmask_hor = 65;
    packet_in.dis_hor = {{ 17235, 17236, 17237, 17238, 17239, 17240, 17241, 17242 }};
    packet_in.bitmask_ver = 132;
    packet_in.dis_ver = {{ 18067, 18068 }};

    mavlink::standard::msg::UAT_DISTANCE_SENSOR packet2{};

    mavlink_msg_uat_distance_sensor_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.bitmask_hor, packet2.bitmask_hor);
    EXPECT_EQ(packet_in.dis_hor, packet2.dis_hor);
    EXPECT_EQ(packet_in.bitmask_ver, packet2.bitmask_ver);
    EXPECT_EQ(packet_in.dis_ver, packet2.dis_ver);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_APRILTAG_SENSOR)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_APRILTAG_SENSOR packet_in{};
    packet_in.sensor_type = 163;
    packet_in.theta_x = 17235;
    packet_in.theta_y = 17339;
    packet_in.dis_vaild = 230;
    packet_in.dis_x = 17443;
    packet_in.dis_y = 17547;
    packet_in.offset_yaw = 17651;

    mavlink::standard::msg::UAT_APRILTAG_SENSOR packet1{};
    mavlink::standard::msg::UAT_APRILTAG_SENSOR packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.sensor_type, packet2.sensor_type);
    EXPECT_EQ(packet1.theta_x, packet2.theta_x);
    EXPECT_EQ(packet1.theta_y, packet2.theta_y);
    EXPECT_EQ(packet1.dis_vaild, packet2.dis_vaild);
    EXPECT_EQ(packet1.dis_x, packet2.dis_x);
    EXPECT_EQ(packet1.dis_y, packet2.dis_y);
    EXPECT_EQ(packet1.offset_yaw, packet2.offset_yaw);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_APRILTAG_SENSOR)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_apriltag_sensor_t packet_c {
         17235, 17339, 17443, 17547, 17651, 163, 230
    };

    mavlink::standard::msg::UAT_APRILTAG_SENSOR packet_in{};
    packet_in.sensor_type = 163;
    packet_in.theta_x = 17235;
    packet_in.theta_y = 17339;
    packet_in.dis_vaild = 230;
    packet_in.dis_x = 17443;
    packet_in.dis_y = 17547;
    packet_in.offset_yaw = 17651;

    mavlink::standard::msg::UAT_APRILTAG_SENSOR packet2{};

    mavlink_msg_uat_apriltag_sensor_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.sensor_type, packet2.sensor_type);
    EXPECT_EQ(packet_in.theta_x, packet2.theta_x);
    EXPECT_EQ(packet_in.theta_y, packet2.theta_y);
    EXPECT_EQ(packet_in.dis_vaild, packet2.dis_vaild);
    EXPECT_EQ(packet_in.dis_x, packet2.dis_x);
    EXPECT_EQ(packet_in.dis_y, packet2.dis_y);
    EXPECT_EQ(packet_in.offset_yaw, packet2.offset_yaw);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_COMMON_CONTROL)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_COMMON_CONTROL packet_in{};
    packet_in.device_id = 963497464;
    packet_in.command = 18899;
    packet_in.param1 = 963497672;
    packet_in.param2 = 963497880;
    packet_in.param3 = 963498088;
    packet_in.param4 = 129.0;
    packet_in.param5 = 157.0;
    packet_in.param6 = 185.0;
    packet_in.param7 = 213.0;

    mavlink::standard::msg::UAT_COMMON_CONTROL packet1{};
    mavlink::standard::msg::UAT_COMMON_CONTROL packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.command, packet2.command);
    EXPECT_EQ(packet1.param1, packet2.param1);
    EXPECT_EQ(packet1.param2, packet2.param2);
    EXPECT_EQ(packet1.param3, packet2.param3);
    EXPECT_EQ(packet1.param4, packet2.param4);
    EXPECT_EQ(packet1.param5, packet2.param5);
    EXPECT_EQ(packet1.param6, packet2.param6);
    EXPECT_EQ(packet1.param7, packet2.param7);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_COMMON_CONTROL)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_common_control_t packet_c {
         963497464, 963497672, 963497880, 963498088, 129.0, 157.0, 185.0, 213.0, 18899
    };

    mavlink::standard::msg::UAT_COMMON_CONTROL packet_in{};
    packet_in.device_id = 963497464;
    packet_in.command = 18899;
    packet_in.param1 = 963497672;
    packet_in.param2 = 963497880;
    packet_in.param3 = 963498088;
    packet_in.param4 = 129.0;
    packet_in.param5 = 157.0;
    packet_in.param6 = 185.0;
    packet_in.param7 = 213.0;

    mavlink::standard::msg::UAT_COMMON_CONTROL packet2{};

    mavlink_msg_uat_common_control_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.command, packet2.command);
    EXPECT_EQ(packet_in.param1, packet2.param1);
    EXPECT_EQ(packet_in.param2, packet2.param2);
    EXPECT_EQ(packet_in.param3, packet2.param3);
    EXPECT_EQ(packet_in.param4, packet2.param4);
    EXPECT_EQ(packet_in.param5, packet2.param5);
    EXPECT_EQ(packet_in.param6, packet2.param6);
    EXPECT_EQ(packet_in.param7, packet2.param7);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_OFFBOARD_STATE)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_OFFBOARD_STATE packet_in{};
    packet_in.temperature = -117;
    packet_in.cpuload = 17235;

    mavlink::standard::msg::UAT_OFFBOARD_STATE packet1{};
    mavlink::standard::msg::UAT_OFFBOARD_STATE packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.temperature, packet2.temperature);
    EXPECT_EQ(packet1.cpuload, packet2.cpuload);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_OFFBOARD_STATE)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_offboard_state_t packet_c {
         17235, -117
    };

    mavlink::standard::msg::UAT_OFFBOARD_STATE packet_in{};
    packet_in.temperature = -117;
    packet_in.cpuload = 17235;

    mavlink::standard::msg::UAT_OFFBOARD_STATE packet2{};

    mavlink_msg_uat_offboard_state_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.temperature, packet2.temperature);
    EXPECT_EQ(packet_in.cpuload, packet2.cpuload);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_BREAKPOINT_RECORD)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_BREAKPOINT_RECORD packet_in{};
    packet_in.breakpoint_lat = 963497464;
    packet_in.breakpoint_lon = 963497672;
    packet_in.breakpoint_alt = 17651;
    packet_in.mission_index = 17755;
    packet_in.reserve1 = 17859;
    packet_in.reserve2 = 17963;
    packet_in.reserve3 = 18067;

    mavlink::standard::msg::UAT_BREAKPOINT_RECORD packet1{};
    mavlink::standard::msg::UAT_BREAKPOINT_RECORD packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.breakpoint_lat, packet2.breakpoint_lat);
    EXPECT_EQ(packet1.breakpoint_lon, packet2.breakpoint_lon);
    EXPECT_EQ(packet1.breakpoint_alt, packet2.breakpoint_alt);
    EXPECT_EQ(packet1.mission_index, packet2.mission_index);
    EXPECT_EQ(packet1.reserve1, packet2.reserve1);
    EXPECT_EQ(packet1.reserve2, packet2.reserve2);
    EXPECT_EQ(packet1.reserve3, packet2.reserve3);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_BREAKPOINT_RECORD)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_breakpoint_record_t packet_c {
         963497464, 963497672, 17651, 17755, 17859, 17963, 18067
    };

    mavlink::standard::msg::UAT_BREAKPOINT_RECORD packet_in{};
    packet_in.breakpoint_lat = 963497464;
    packet_in.breakpoint_lon = 963497672;
    packet_in.breakpoint_alt = 17651;
    packet_in.mission_index = 17755;
    packet_in.reserve1 = 17859;
    packet_in.reserve2 = 17963;
    packet_in.reserve3 = 18067;

    mavlink::standard::msg::UAT_BREAKPOINT_RECORD packet2{};

    mavlink_msg_uat_breakpoint_record_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.breakpoint_lat, packet2.breakpoint_lat);
    EXPECT_EQ(packet_in.breakpoint_lon, packet2.breakpoint_lon);
    EXPECT_EQ(packet_in.breakpoint_alt, packet2.breakpoint_alt);
    EXPECT_EQ(packet_in.mission_index, packet2.mission_index);
    EXPECT_EQ(packet_in.reserve1, packet2.reserve1);
    EXPECT_EQ(packet_in.reserve2, packet2.reserve2);
    EXPECT_EQ(packet_in.reserve3, packet2.reserve3);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_CAMERA_STATUS)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_CAMERA_STATUS packet_in{};
    packet_in.visible_state = 175;
    packet_in.ir_state = 242;
    packet_in.laser_state = 53;
    packet_in.visible_zoom = 17651;
    packet_in.ir_zoom = 17755;
    packet_in.laser_distance = 17859;
    packet_in.camera_state = 120;
    packet_in.target_lon_deg_1e7 = 963497464;
    packet_in.target_lat_deg_1e7 = 963497672;

    mavlink::standard::msg::UAT_CAMERA_STATUS packet1{};
    mavlink::standard::msg::UAT_CAMERA_STATUS packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.visible_state, packet2.visible_state);
    EXPECT_EQ(packet1.ir_state, packet2.ir_state);
    EXPECT_EQ(packet1.laser_state, packet2.laser_state);
    EXPECT_EQ(packet1.visible_zoom, packet2.visible_zoom);
    EXPECT_EQ(packet1.ir_zoom, packet2.ir_zoom);
    EXPECT_EQ(packet1.laser_distance, packet2.laser_distance);
    EXPECT_EQ(packet1.camera_state, packet2.camera_state);
    EXPECT_EQ(packet1.target_lon_deg_1e7, packet2.target_lon_deg_1e7);
    EXPECT_EQ(packet1.target_lat_deg_1e7, packet2.target_lat_deg_1e7);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_CAMERA_STATUS)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_camera_status_t packet_c {
         963497464, 963497672, 17651, 17755, 17859, 175, 242, 53, 120
    };

    mavlink::standard::msg::UAT_CAMERA_STATUS packet_in{};
    packet_in.visible_state = 175;
    packet_in.ir_state = 242;
    packet_in.laser_state = 53;
    packet_in.visible_zoom = 17651;
    packet_in.ir_zoom = 17755;
    packet_in.laser_distance = 17859;
    packet_in.camera_state = 120;
    packet_in.target_lon_deg_1e7 = 963497464;
    packet_in.target_lat_deg_1e7 = 963497672;

    mavlink::standard::msg::UAT_CAMERA_STATUS packet2{};

    mavlink_msg_uat_camera_status_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.visible_state, packet2.visible_state);
    EXPECT_EQ(packet_in.ir_state, packet2.ir_state);
    EXPECT_EQ(packet_in.laser_state, packet2.laser_state);
    EXPECT_EQ(packet_in.visible_zoom, packet2.visible_zoom);
    EXPECT_EQ(packet_in.ir_zoom, packet2.ir_zoom);
    EXPECT_EQ(packet_in.laser_distance, packet2.laser_distance);
    EXPECT_EQ(packet_in.camera_state, packet2.camera_state);
    EXPECT_EQ(packet_in.target_lon_deg_1e7, packet2.target_lon_deg_1e7);
    EXPECT_EQ(packet_in.target_lat_deg_1e7, packet2.target_lat_deg_1e7);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_GAUSS)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_GAUSS packet_in{};
    packet_in.bitmask_hor = 53;
    packet_in.vehicle_deg6_zoom = 120;
    packet_in.vehilce_x = 963497464;
    packet_in.vehilce_y = 963497672;
    packet_in.target_deg6_zoom = -69;
    packet_in.target_x = 963497880;
    packet_in.target_y = 963498088;

    mavlink::standard::msg::UAT_GAUSS packet1{};
    mavlink::standard::msg::UAT_GAUSS packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.bitmask_hor, packet2.bitmask_hor);
    EXPECT_EQ(packet1.vehicle_deg6_zoom, packet2.vehicle_deg6_zoom);
    EXPECT_EQ(packet1.vehilce_x, packet2.vehilce_x);
    EXPECT_EQ(packet1.vehilce_y, packet2.vehilce_y);
    EXPECT_EQ(packet1.target_deg6_zoom, packet2.target_deg6_zoom);
    EXPECT_EQ(packet1.target_x, packet2.target_x);
    EXPECT_EQ(packet1.target_y, packet2.target_y);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_GAUSS)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_gauss_t packet_c {
         963497464, 963497672, 963497880, 963498088, 53, 120, -69
    };

    mavlink::standard::msg::UAT_GAUSS packet_in{};
    packet_in.bitmask_hor = 53;
    packet_in.vehicle_deg6_zoom = 120;
    packet_in.vehilce_x = 963497464;
    packet_in.vehilce_y = 963497672;
    packet_in.target_deg6_zoom = -69;
    packet_in.target_x = 963497880;
    packet_in.target_y = 963498088;

    mavlink::standard::msg::UAT_GAUSS packet2{};

    mavlink_msg_uat_gauss_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.bitmask_hor, packet2.bitmask_hor);
    EXPECT_EQ(packet_in.vehicle_deg6_zoom, packet2.vehicle_deg6_zoom);
    EXPECT_EQ(packet_in.vehilce_x, packet2.vehilce_x);
    EXPECT_EQ(packet_in.vehilce_y, packet2.vehilce_y);
    EXPECT_EQ(packet_in.target_deg6_zoom, packet2.target_deg6_zoom);
    EXPECT_EQ(packet_in.target_x, packet2.target_x);
    EXPECT_EQ(packet_in.target_y, packet2.target_y);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_COMMON_STATUS)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_COMMON_STATUS packet_in{};
    packet_in.device_id = 963497464;
    packet_in.type = 18899;
    packet_in.param1 = 963497672;
    packet_in.param2 = 963497880;
    packet_in.param3 = 963498088;
    packet_in.param4 = 129.0;
    packet_in.param5 = 157.0;
    packet_in.param6 = 185.0;
    packet_in.param7 = 213.0;

    mavlink::standard::msg::UAT_COMMON_STATUS packet1{};
    mavlink::standard::msg::UAT_COMMON_STATUS packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.type, packet2.type);
    EXPECT_EQ(packet1.param1, packet2.param1);
    EXPECT_EQ(packet1.param2, packet2.param2);
    EXPECT_EQ(packet1.param3, packet2.param3);
    EXPECT_EQ(packet1.param4, packet2.param4);
    EXPECT_EQ(packet1.param5, packet2.param5);
    EXPECT_EQ(packet1.param6, packet2.param6);
    EXPECT_EQ(packet1.param7, packet2.param7);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_COMMON_STATUS)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_common_status_t packet_c {
         963497464, 963497672, 963497880, 963498088, 129.0, 157.0, 185.0, 213.0, 18899
    };

    mavlink::standard::msg::UAT_COMMON_STATUS packet_in{};
    packet_in.device_id = 963497464;
    packet_in.type = 18899;
    packet_in.param1 = 963497672;
    packet_in.param2 = 963497880;
    packet_in.param3 = 963498088;
    packet_in.param4 = 129.0;
    packet_in.param5 = 157.0;
    packet_in.param6 = 185.0;
    packet_in.param7 = 213.0;

    mavlink::standard::msg::UAT_COMMON_STATUS packet2{};

    mavlink_msg_uat_common_status_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.type, packet2.type);
    EXPECT_EQ(packet_in.param1, packet2.param1);
    EXPECT_EQ(packet_in.param2, packet2.param2);
    EXPECT_EQ(packet_in.param3, packet2.param3);
    EXPECT_EQ(packet_in.param4, packet2.param4);
    EXPECT_EQ(packet_in.param5, packet2.param5);
    EXPECT_EQ(packet_in.param6, packet2.param6);
    EXPECT_EQ(packet_in.param7, packet2.param7);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_BATTERY_STATUS)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_BATTERY_STATUS packet_in{};
    packet_in.device_id = 963497464;
    packet_in.state = 17651;
    packet_in.health = 137;
    packet_in.voltage_battery = 17755;
    packet_in.current_battery = 17859;
    packet_in.battery_remaining = -52;
    packet_in.time_remaining = 963497672;
    packet_in.temperature = 15;
    packet_in.cycle_count = 17963;
    packet_in.voltages = {{ 18067, 18068, 18069, 18070, 18071, 18072, 18073, 18074, 18075, 18076, 18077, 18078, 18079, 18080 }};

    mavlink::standard::msg::UAT_BATTERY_STATUS packet1{};
    mavlink::standard::msg::UAT_BATTERY_STATUS packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.state, packet2.state);
    EXPECT_EQ(packet1.health, packet2.health);
    EXPECT_EQ(packet1.voltage_battery, packet2.voltage_battery);
    EXPECT_EQ(packet1.current_battery, packet2.current_battery);
    EXPECT_EQ(packet1.battery_remaining, packet2.battery_remaining);
    EXPECT_EQ(packet1.time_remaining, packet2.time_remaining);
    EXPECT_EQ(packet1.temperature, packet2.temperature);
    EXPECT_EQ(packet1.cycle_count, packet2.cycle_count);
    EXPECT_EQ(packet1.voltages, packet2.voltages);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_BATTERY_STATUS)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_battery_status_t packet_c {
         963497464, 963497672, 17651, 17755, 17859, 17963, { 18067, 18068, 18069, 18070, 18071, 18072, 18073, 18074, 18075, 18076, 18077, 18078, 18079, 18080 }, 137, -52, 15
    };

    mavlink::standard::msg::UAT_BATTERY_STATUS packet_in{};
    packet_in.device_id = 963497464;
    packet_in.state = 17651;
    packet_in.health = 137;
    packet_in.voltage_battery = 17755;
    packet_in.current_battery = 17859;
    packet_in.battery_remaining = -52;
    packet_in.time_remaining = 963497672;
    packet_in.temperature = 15;
    packet_in.cycle_count = 17963;
    packet_in.voltages = {{ 18067, 18068, 18069, 18070, 18071, 18072, 18073, 18074, 18075, 18076, 18077, 18078, 18079, 18080 }};

    mavlink::standard::msg::UAT_BATTERY_STATUS packet2{};

    mavlink_msg_uat_battery_status_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.state, packet2.state);
    EXPECT_EQ(packet_in.health, packet2.health);
    EXPECT_EQ(packet_in.voltage_battery, packet2.voltage_battery);
    EXPECT_EQ(packet_in.current_battery, packet2.current_battery);
    EXPECT_EQ(packet_in.battery_remaining, packet2.battery_remaining);
    EXPECT_EQ(packet_in.time_remaining, packet2.time_remaining);
    EXPECT_EQ(packet_in.temperature, packet2.temperature);
    EXPECT_EQ(packet_in.cycle_count, packet2.cycle_count);
    EXPECT_EQ(packet_in.voltages, packet2.voltages);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_SYS_STATUS)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_SYS_STATUS packet_in{};
    packet_in.event_code1 = 93372036854775807ULL;
    packet_in.event_code2 = 93372036854776311ULL;
    packet_in.event_code3 = 93372036854776815ULL;
    packet_in.event_code4 = 93372036854777319ULL;

    mavlink::standard::msg::UAT_SYS_STATUS packet1{};
    mavlink::standard::msg::UAT_SYS_STATUS packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.event_code1, packet2.event_code1);
    EXPECT_EQ(packet1.event_code2, packet2.event_code2);
    EXPECT_EQ(packet1.event_code3, packet2.event_code3);
    EXPECT_EQ(packet1.event_code4, packet2.event_code4);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_SYS_STATUS)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_sys_status_t packet_c {
         93372036854775807ULL, 93372036854776311ULL, 93372036854776815ULL, 93372036854777319ULL
    };

    mavlink::standard::msg::UAT_SYS_STATUS packet_in{};
    packet_in.event_code1 = 93372036854775807ULL;
    packet_in.event_code2 = 93372036854776311ULL;
    packet_in.event_code3 = 93372036854776815ULL;
    packet_in.event_code4 = 93372036854777319ULL;

    mavlink::standard::msg::UAT_SYS_STATUS packet2{};

    mavlink_msg_uat_sys_status_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.event_code1, packet2.event_code1);
    EXPECT_EQ(packet_in.event_code2, packet2.event_code2);
    EXPECT_EQ(packet_in.event_code3, packet2.event_code3);
    EXPECT_EQ(packet_in.event_code4, packet2.event_code4);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_UPGRADE_FRAME)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_UPGRADE_FRAME packet_in{};
    packet_in.gcs_security_key = 963497464;
    packet_in.device_security_key = 963497672;
    packet_in.vaild_len = 29;
    packet_in.buffer = {{ 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159 }};

    mavlink::standard::msg::UAT_UPGRADE_FRAME packet1{};
    mavlink::standard::msg::UAT_UPGRADE_FRAME packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.gcs_security_key, packet2.gcs_security_key);
    EXPECT_EQ(packet1.device_security_key, packet2.device_security_key);
    EXPECT_EQ(packet1.vaild_len, packet2.vaild_len);
    EXPECT_EQ(packet1.buffer, packet2.buffer);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_UPGRADE_FRAME)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_upgrade_frame_t packet_c {
         963497464, 963497672, 29, { 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159 }
    };

    mavlink::standard::msg::UAT_UPGRADE_FRAME packet_in{};
    packet_in.gcs_security_key = 963497464;
    packet_in.device_security_key = 963497672;
    packet_in.vaild_len = 29;
    packet_in.buffer = {{ 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159 }};

    mavlink::standard::msg::UAT_UPGRADE_FRAME packet2{};

    mavlink_msg_uat_upgrade_frame_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.gcs_security_key, packet2.gcs_security_key);
    EXPECT_EQ(packet_in.device_security_key, packet2.device_security_key);
    EXPECT_EQ(packet_in.vaild_len, packet2.vaild_len);
    EXPECT_EQ(packet_in.buffer, packet2.buffer);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_ROSTEST)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_ROSTEST packet_in{};
    packet_in.cmd = 5;

    mavlink::standard::msg::UAT_ROSTEST packet1{};
    mavlink::standard::msg::UAT_ROSTEST packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.cmd, packet2.cmd);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_ROSTEST)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_rostest_t packet_c {
         5
    };

    mavlink::standard::msg::UAT_ROSTEST packet_in{};
    packet_in.cmd = 5;

    mavlink::standard::msg::UAT_ROSTEST packet2{};

    mavlink_msg_uat_rostest_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.cmd, packet2.cmd);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_UPGRADE_CMD)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_UPGRADE_CMD packet_in{};
    packet_in.gcs_security_key = 963497464;
    packet_in.device_security_key = 963497672;
    packet_in.cmd_type = 41;
    packet_in.value = 963497880;

    mavlink::standard::msg::UAT_UPGRADE_CMD packet1{};
    mavlink::standard::msg::UAT_UPGRADE_CMD packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.gcs_security_key, packet2.gcs_security_key);
    EXPECT_EQ(packet1.device_security_key, packet2.device_security_key);
    EXPECT_EQ(packet1.cmd_type, packet2.cmd_type);
    EXPECT_EQ(packet1.value, packet2.value);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_UPGRADE_CMD)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_upgrade_cmd_t packet_c {
         963497464, 963497672, 963497880, 41
    };

    mavlink::standard::msg::UAT_UPGRADE_CMD packet_in{};
    packet_in.gcs_security_key = 963497464;
    packet_in.device_security_key = 963497672;
    packet_in.cmd_type = 41;
    packet_in.value = 963497880;

    mavlink::standard::msg::UAT_UPGRADE_CMD packet2{};

    mavlink_msg_uat_upgrade_cmd_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.gcs_security_key, packet2.gcs_security_key);
    EXPECT_EQ(packet_in.device_security_key, packet2.device_security_key);
    EXPECT_EQ(packet_in.cmd_type, packet2.cmd_type);
    EXPECT_EQ(packet_in.value, packet2.value);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_PERIPHERAL_VERSION)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_PERIPHERAL_VERSION packet_in{};
    packet_in.device_type = 963497464;
    packet_in.device_id = 963497672;
    packet_in.firmware_version = 963497880;
    packet_in.firmware_git_hash = 963498088;
    packet_in.hardware_version = 963498296;
    packet_in.uid = {{ 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82 }};

    mavlink::standard::msg::UAT_PERIPHERAL_VERSION packet1{};
    mavlink::standard::msg::UAT_PERIPHERAL_VERSION packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.device_type, packet2.device_type);
    EXPECT_EQ(packet1.device_id, packet2.device_id);
    EXPECT_EQ(packet1.firmware_version, packet2.firmware_version);
    EXPECT_EQ(packet1.firmware_git_hash, packet2.firmware_git_hash);
    EXPECT_EQ(packet1.hardware_version, packet2.hardware_version);
    EXPECT_EQ(packet1.uid, packet2.uid);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_PERIPHERAL_VERSION)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_peripheral_version_t packet_c {
         963497464, 963497672, 963497880, 963498088, 963498296, { 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82 }
    };

    mavlink::standard::msg::UAT_PERIPHERAL_VERSION packet_in{};
    packet_in.device_type = 963497464;
    packet_in.device_id = 963497672;
    packet_in.firmware_version = 963497880;
    packet_in.firmware_git_hash = 963498088;
    packet_in.hardware_version = 963498296;
    packet_in.uid = {{ 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82 }};

    mavlink::standard::msg::UAT_PERIPHERAL_VERSION packet2{};

    mavlink_msg_uat_peripheral_version_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.device_type, packet2.device_type);
    EXPECT_EQ(packet_in.device_id, packet2.device_id);
    EXPECT_EQ(packet_in.firmware_version, packet2.firmware_version);
    EXPECT_EQ(packet_in.firmware_git_hash, packet2.firmware_git_hash);
    EXPECT_EQ(packet_in.hardware_version, packet2.hardware_version);
    EXPECT_EQ(packet_in.uid, packet2.uid);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, UAT_APRILTAG_HIL)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::UAT_APRILTAG_HIL packet_in{};
    packet_in.position_x = 17.0;
    packet_in.position_y = 45.0;
    packet_in.position_z = 73.0;
    packet_in.roll = 101.0;
    packet_in.pitch = 129.0;
    packet_in.yaw = 157.0;

    mavlink::standard::msg::UAT_APRILTAG_HIL packet1{};
    mavlink::standard::msg::UAT_APRILTAG_HIL packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.position_x, packet2.position_x);
    EXPECT_EQ(packet1.position_y, packet2.position_y);
    EXPECT_EQ(packet1.position_z, packet2.position_z);
    EXPECT_EQ(packet1.roll, packet2.roll);
    EXPECT_EQ(packet1.pitch, packet2.pitch);
    EXPECT_EQ(packet1.yaw, packet2.yaw);
}

#ifdef TEST_INTEROP
TEST(standard_interop, UAT_APRILTAG_HIL)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_uat_apriltag_hil_t packet_c {
         17.0, 45.0, 73.0, 101.0, 129.0, 157.0
    };

    mavlink::standard::msg::UAT_APRILTAG_HIL packet_in{};
    packet_in.position_x = 17.0;
    packet_in.position_y = 45.0;
    packet_in.position_z = 73.0;
    packet_in.roll = 101.0;
    packet_in.pitch = 129.0;
    packet_in.yaw = 157.0;

    mavlink::standard::msg::UAT_APRILTAG_HIL packet2{};

    mavlink_msg_uat_apriltag_hil_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.position_x, packet2.position_x);
    EXPECT_EQ(packet_in.position_y, packet2.position_y);
    EXPECT_EQ(packet_in.position_z, packet2.position_z);
    EXPECT_EQ(packet_in.roll, packet2.roll);
    EXPECT_EQ(packet_in.pitch, packet2.pitch);
    EXPECT_EQ(packet_in.yaw, packet2.yaw);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif

TEST(standard, SKY_HANGAR_PERIPHERY_INFO)
{
    mavlink::mavlink_message_t msg;
    mavlink::MsgMap map1(msg);
    mavlink::MsgMap map2(msg);

    mavlink::standard::msg::SKY_HANGAR_PERIPHERY_INFO packet_in{};
    packet_in.rainfall = 17.0;
    packet_in.wind_speed = 45.0;
    packet_in.wind_direction = 73.0;
    packet_in.uv_intensity = 101.0;
    packet_in.light_intensity = 129.0;
    packet_in.outdoor_temperature = 157.0;
    packet_in.indoor_temperature = 185.0;
    packet_in.indoor_humidity = 213.0;
    packet_in.outdoor_humidity = 241.0;
    packet_in.pressure = 269.0;

    mavlink::standard::msg::SKY_HANGAR_PERIPHERY_INFO packet1{};
    mavlink::standard::msg::SKY_HANGAR_PERIPHERY_INFO packet2{};

    packet1 = packet_in;

    //std::cout << packet1.to_yaml() << std::endl;

    packet1.serialize(map1);

    mavlink::mavlink_finalize_message(&msg, 1, 1, packet1.MIN_LENGTH, packet1.LENGTH, packet1.CRC_EXTRA);

    packet2.deserialize(map2);

    EXPECT_EQ(packet1.rainfall, packet2.rainfall);
    EXPECT_EQ(packet1.wind_speed, packet2.wind_speed);
    EXPECT_EQ(packet1.wind_direction, packet2.wind_direction);
    EXPECT_EQ(packet1.uv_intensity, packet2.uv_intensity);
    EXPECT_EQ(packet1.light_intensity, packet2.light_intensity);
    EXPECT_EQ(packet1.outdoor_temperature, packet2.outdoor_temperature);
    EXPECT_EQ(packet1.indoor_temperature, packet2.indoor_temperature);
    EXPECT_EQ(packet1.indoor_humidity, packet2.indoor_humidity);
    EXPECT_EQ(packet1.outdoor_humidity, packet2.outdoor_humidity);
    EXPECT_EQ(packet1.pressure, packet2.pressure);
}

#ifdef TEST_INTEROP
TEST(standard_interop, SKY_HANGAR_PERIPHERY_INFO)
{
    mavlink_message_t msg;

    // to get nice print
    memset(&msg, 0, sizeof(msg));

    mavlink_sky_hangar_periphery_info_t packet_c {
         17.0, 45.0, 73.0, 101.0, 129.0, 157.0, 185.0, 213.0, 241.0, 269.0
    };

    mavlink::standard::msg::SKY_HANGAR_PERIPHERY_INFO packet_in{};
    packet_in.rainfall = 17.0;
    packet_in.wind_speed = 45.0;
    packet_in.wind_direction = 73.0;
    packet_in.uv_intensity = 101.0;
    packet_in.light_intensity = 129.0;
    packet_in.outdoor_temperature = 157.0;
    packet_in.indoor_temperature = 185.0;
    packet_in.indoor_humidity = 213.0;
    packet_in.outdoor_humidity = 241.0;
    packet_in.pressure = 269.0;

    mavlink::standard::msg::SKY_HANGAR_PERIPHERY_INFO packet2{};

    mavlink_msg_sky_hangar_periphery_info_encode(1, 1, &msg, &packet_c);

    // simulate message-handling callback
    [&packet2](const mavlink_message_t *cmsg) {
        MsgMap map2(cmsg);

        packet2.deserialize(map2);
    } (&msg);

    EXPECT_EQ(packet_in.rainfall, packet2.rainfall);
    EXPECT_EQ(packet_in.wind_speed, packet2.wind_speed);
    EXPECT_EQ(packet_in.wind_direction, packet2.wind_direction);
    EXPECT_EQ(packet_in.uv_intensity, packet2.uv_intensity);
    EXPECT_EQ(packet_in.light_intensity, packet2.light_intensity);
    EXPECT_EQ(packet_in.outdoor_temperature, packet2.outdoor_temperature);
    EXPECT_EQ(packet_in.indoor_temperature, packet2.indoor_temperature);
    EXPECT_EQ(packet_in.indoor_humidity, packet2.indoor_humidity);
    EXPECT_EQ(packet_in.outdoor_humidity, packet2.outdoor_humidity);
    EXPECT_EQ(packet_in.pressure, packet2.pressure);

#ifdef PRINT_MSG
    PRINT_MSG(msg);
#endif
}
#endif
