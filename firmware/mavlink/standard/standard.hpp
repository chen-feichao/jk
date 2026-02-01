/** @file
 *	@brief MAVLink comm protocol generated from standard.xml
 *	@see http://mavlink.org
 */

#pragma once

#include <array>
#include <cstdint>
#include <sstream>

#ifndef MAVLINK_STX
#define MAVLINK_STX 253
#endif

#include "../message.hpp"

namespace mavlink {
namespace standard {

/**
 * Array of msg_entry needed for @p mavlink_parse_char() (through @p mavlink_get_msg_entry())
 */
constexpr std::array<mavlink_msg_entry_t, 239> MESSAGE_ENTRIES {{ {0, 50, 9, 9, 0, 0, 0}, {1, 124, 31, 31, 0, 0, 0}, {2, 137, 12, 12, 0, 0, 0}, {4, 237, 14, 14, 3, 12, 13}, {5, 217, 28, 28, 1, 0, 0}, {6, 104, 3, 3, 0, 0, 0}, {7, 119, 32, 32, 0, 0, 0}, {8, 117, 36, 36, 0, 0, 0}, {11, 89, 6, 6, 1, 4, 0}, {19, 137, 24, 24, 3, 4, 5}, {20, 214, 20, 20, 3, 2, 3}, {21, 159, 2, 2, 3, 0, 1}, {22, 220, 25, 25, 0, 0, 0}, {23, 168, 23, 23, 3, 4, 5}, {24, 24, 30, 52, 0, 0, 0}, {25, 23, 101, 101, 0, 0, 0}, {26, 170, 22, 24, 0, 0, 0}, {27, 144, 26, 29, 0, 0, 0}, {28, 67, 16, 16, 0, 0, 0}, {29, 115, 14, 16, 0, 0, 0}, {30, 39, 28, 28, 0, 0, 0}, {31, 246, 32, 48, 0, 0, 0}, {32, 185, 28, 28, 0, 0, 0}, {33, 104, 28, 28, 0, 0, 0}, {34, 237, 22, 22, 0, 0, 0}, {35, 244, 22, 22, 0, 0, 0}, {36, 222, 21, 37, 0, 0, 0}, {37, 212, 6, 7, 3, 4, 5}, {38, 9, 6, 7, 3, 4, 5}, {39, 254, 37, 38, 3, 32, 33}, {40, 230, 4, 5, 3, 2, 3}, {41, 28, 4, 4, 3, 2, 3}, {42, 28, 2, 2, 0, 0, 0}, {43, 132, 2, 3, 3, 0, 1}, {44, 221, 4, 5, 3, 2, 3}, {45, 232, 2, 3, 3, 0, 1}, {46, 11, 2, 2, 0, 0, 0}, {47, 153, 3, 4, 3, 0, 1}, {48, 41, 13, 21, 1, 12, 0}, {49, 39, 12, 20, 0, 0, 0}, {50, 78, 37, 37, 3, 18, 19}, {51, 196, 4, 5, 3, 2, 3}, {52, 132, 7, 7, 0, 0, 0}, {54, 15, 27, 27, 3, 24, 25}, {55, 3, 25, 25, 0, 0, 0}, {61, 167, 72, 72, 0, 0, 0}, {62, 183, 26, 26, 0, 0, 0}, {63, 119, 181, 181, 0, 0, 0}, {64, 191, 225, 225, 0, 0, 0}, {65, 118, 42, 42, 0, 0, 0}, {66, 148, 6, 6, 3, 2, 3}, {67, 21, 4, 4, 0, 0, 0}, {69, 243, 11, 11, 1, 10, 0}, {70, 124, 18, 38, 3, 16, 17}, {73, 38, 37, 38, 3, 32, 33}, {74, 20, 20, 20, 0, 0, 0}, {75, 158, 35, 35, 3, 30, 31}, {76, 152, 33, 33, 3, 30, 31}, {77, 143, 3, 10, 3, 8, 9}, {80, 14, 4, 4, 3, 2, 3}, {81, 106, 22, 22, 0, 0, 0}, {82, 49, 39, 51, 3, 36, 37}, {83, 22, 37, 37, 0, 0, 0}, {84, 143, 53, 53, 3, 50, 51}, {85, 140, 51, 51, 0, 0, 0}, {86, 5, 53, 53, 3, 50, 51}, {87, 150, 51, 51, 0, 0, 0}, {89, 231, 28, 28, 0, 0, 0}, {90, 109, 72, 72, 0, 0, 0}, {91, 63, 42, 42, 0, 0, 0}, {92, 54, 33, 33, 0, 0, 0}, {93, 47, 81, 81, 0, 0, 0}, {100, 175, 26, 34, 0, 0, 0}, {101, 102, 32, 117, 0, 0, 0}, {102, 158, 32, 117, 0, 0, 0}, {103, 208, 20, 57, 0, 0, 0}, {104, 56, 32, 116, 0, 0, 0}, {105, 93, 62, 63, 0, 0, 0}, {106, 138, 44, 44, 0, 0, 0}, {107, 108, 64, 65, 0, 0, 0}, {108, 32, 84, 84, 0, 0, 0}, {109, 185, 9, 9, 0, 0, 0}, {110, 84, 254, 254, 3, 1, 2}, {111, 34, 16, 16, 0, 0, 0}, {112, 174, 12, 12, 0, 0, 0}, {113, 124, 36, 39, 0, 0, 0}, {114, 237, 44, 44, 0, 0, 0}, {115, 4, 64, 64, 0, 0, 0}, {116, 76, 22, 24, 0, 0, 0}, {117, 128, 6, 6, 3, 4, 5}, {118, 56, 14, 14, 0, 0, 0}, {119, 116, 12, 12, 3, 10, 11}, {120, 134, 97, 97, 0, 0, 0}, {121, 237, 2, 2, 3, 0, 1}, {122, 203, 2, 2, 3, 0, 1}, {123, 250, 113, 113, 3, 0, 1}, {124, 87, 35, 57, 0, 0, 0}, {125, 203, 6, 6, 0, 0, 0}, {126, 220, 79, 79, 0, 0, 0}, {127, 25, 35, 35, 0, 0, 0}, {128, 226, 35, 35, 0, 0, 0}, {129, 46, 22, 24, 0, 0, 0}, {130, 29, 13, 13, 0, 0, 0}, {131, 223, 255, 255, 0, 0, 0}, {132, 85, 14, 39, 0, 0, 0}, {133, 6, 18, 18, 0, 0, 0}, {134, 229, 43, 43, 0, 0, 0}, {135, 203, 8, 8, 0, 0, 0}, {136, 1, 22, 22, 0, 0, 0}, {137, 195, 14, 16, 0, 0, 0}, {138, 109, 36, 120, 0, 0, 0}, {139, 168, 43, 43, 3, 41, 42}, {140, 181, 41, 41, 0, 0, 0}, {141, 47, 32, 32, 0, 0, 0}, {142, 72, 243, 243, 0, 0, 0}, {143, 131, 14, 16, 0, 0, 0}, {144, 127, 93, 93, 0, 0, 0}, {146, 103, 100, 100, 0, 0, 0}, {147, 154, 36, 54, 0, 0, 0}, {148, 178, 60, 78, 0, 0, 0}, {149, 200, 30, 60, 0, 0, 0}, {162, 189, 8, 9, 0, 0, 0}, {180, 142, 81, 81, 0, 0, 0}, {181, 35, 69, 69, 0, 0, 0}, {182, 48, 34, 34, 0, 0, 0}, {183, 218, 34, 34, 0, 0, 0}, {184, 60, 11, 11, 0, 0, 0}, {185, 38, 26, 26, 0, 0, 0}, {186, 235, 38, 38, 0, 0, 0}, {187, 200, 22, 22, 0, 0, 0}, {188, 187, 12, 12, 0, 0, 0}, {189, 162, 34, 34, 0, 0, 0}, {190, 111, 3, 3, 0, 0, 0}, {191, 162, 18, 18, 0, 0, 0}, {192, 36, 44, 54, 0, 0, 0}, {193, 52, 18, 18, 0, 0, 0}, {194, 84, 19, 19, 0, 0, 0}, {195, 40, 34, 34, 0, 0, 0}, {196, 130, 47, 47, 0, 0, 0}, {197, 82, 32, 32, 0, 0, 0}, {225, 208, 65, 65, 0, 0, 0}, {226, 95, 73, 73, 0, 0, 0}, {227, 237, 1, 1, 0, 0, 0}, {228, 114, 13, 13, 0, 0, 0}, {229, 153, 38, 38, 0, 0, 0}, {230, 163, 42, 42, 0, 0, 0}, {231, 105, 40, 40, 0, 0, 0}, {232, 151, 63, 65, 0, 0, 0}, {233, 35, 182, 182, 0, 0, 0}, {234, 150, 40, 40, 0, 0, 0}, {235, 179, 42, 42, 0, 0, 0}, {241, 90, 32, 32, 0, 0, 0}, {242, 104, 52, 60, 0, 0, 0}, {243, 85, 53, 61, 1, 52, 0}, {244, 95, 6, 6, 0, 0, 0}, {245, 130, 2, 2, 0, 0, 0}, {246, 184, 38, 38, 0, 0, 0}, {247, 81, 19, 19, 0, 0, 0}, {248, 8, 254, 254, 3, 3, 4}, {249, 204, 36, 36, 0, 0, 0}, {250, 49, 30, 30, 0, 0, 0}, {251, 170, 18, 18, 0, 0, 0}, {252, 44, 18, 18, 0, 0, 0}, {253, 83, 51, 54, 0, 0, 0}, {254, 46, 9, 9, 0, 0, 0}, {256, 71, 42, 42, 3, 8, 9}, {257, 131, 9, 9, 0, 0, 0}, {258, 187, 32, 232, 3, 0, 1}, {259, 92, 235, 235, 0, 0, 0}, {260, 146, 5, 13, 0, 0, 0}, {261, 179, 27, 60, 0, 0, 0}, {262, 12, 18, 22, 0, 0, 0}, {263, 133, 255, 255, 0, 0, 0}, {264, 49, 28, 28, 0, 0, 0}, {265, 26, 16, 20, 0, 0, 0}, {266, 193, 255, 255, 3, 2, 3}, {267, 35, 255, 255, 3, 2, 3}, {268, 14, 4, 4, 3, 2, 3}, {269, 109, 213, 213, 0, 0, 0}, {270, 59, 19, 19, 0, 0, 0}, {271, 22, 52, 52, 0, 0, 0}, {275, 126, 31, 31, 0, 0, 0}, {276, 18, 49, 49, 0, 0, 0}, {280, 70, 33, 33, 0, 0, 0}, {281, 48, 13, 13, 0, 0, 0}, {282, 123, 35, 35, 3, 32, 33}, {283, 74, 144, 144, 0, 0, 0}, {284, 99, 32, 32, 3, 30, 31}, {285, 137, 40, 40, 3, 38, 39}, {286, 210, 53, 53, 3, 50, 51}, {287, 1, 23, 23, 3, 20, 21}, {288, 20, 23, 23, 3, 20, 21}, {290, 221, 42, 42, 0, 0, 0}, {291, 10, 57, 57, 0, 0, 0}, {299, 19, 96, 98, 0, 0, 0}, {300, 217, 22, 22, 0, 0, 0}, {301, 243, 58, 58, 0, 0, 0}, {310, 28, 17, 17, 0, 0, 0}, {311, 95, 116, 116, 0, 0, 0}, {320, 243, 20, 20, 3, 2, 3}, {321, 88, 2, 2, 3, 0, 1}, {322, 243, 149, 149, 0, 0, 0}, {323, 78, 147, 147, 3, 0, 1}, {324, 132, 146, 146, 0, 0, 0}, {330, 23, 158, 167, 0, 0, 0}, {331, 91, 230, 232, 0, 0, 0}, {332, 236, 239, 239, 0, 0, 0}, {333, 231, 109, 109, 0, 0, 0}, {334, 72, 10, 10, 0, 0, 0}, {335, 225, 24, 24, 0, 0, 0}, {336, 245, 84, 84, 0, 0, 0}, {339, 199, 5, 5, 0, 0, 0}, {340, 99, 70, 70, 0, 0, 0}, {350, 232, 20, 252, 0, 0, 0}, {360, 11, 25, 25, 0, 0, 0}, {370, 75, 87, 109, 0, 0, 0}, {373, 117, 42, 42, 0, 0, 0}, {375, 251, 140, 140, 0, 0, 0}, {380, 232, 20, 20, 0, 0, 0}, {385, 147, 133, 133, 3, 2, 3}, {390, 156, 238, 238, 0, 0, 0}, {395, 0, 212, 212, 0, 0, 0}, {400, 110, 254, 254, 3, 4, 5}, {401, 183, 6, 6, 3, 4, 5}, {410, 160, 53, 53, 0, 0, 0}, {411, 106, 3, 3, 0, 0, 0}, {412, 33, 6, 6, 3, 4, 5}, {413, 77, 7, 7, 3, 4, 5}, {889, 62, 24, 24, 0, 0, 0}, {9000, 113, 137, 137, 0, 0, 0}, {9005, 117, 34, 34, 0, 0, 0}, {10000, 102, 40, 40, 0, 0, 0}, {12900, 114, 44, 44, 3, 0, 1}, {12901, 254, 59, 59, 3, 30, 31}, {12902, 49, 53, 53, 3, 4, 5}, {12903, 249, 46, 46, 3, 0, 1}, {12904, 203, 46, 46, 3, 20, 21}, {12905, 49, 43, 43, 3, 0, 1}, {12915, 62, 254, 254, 3, 0, 1} }};

//! MAVLINK VERSION
constexpr auto MAVLINK_VERSION = 2;


// ENUM DEFINITIONS


/** @brief mount command type and description */
enum class UAT_MOUNT_MODE
{
    MODE_FIX_YAW=1, /*  fix gimbal absolute yaw | */
    MODE_FOLLOW_YAW=2, /* gimbal yaw follow with vehicle | */
};

//! UAT_MOUNT_MODE ENUM_END
constexpr auto UAT_MOUNT_MODE_ENUM_END = 3;

/** @brief mount command type and description */
enum class CTL_POINT_MODE
{
    MOVE=1, /* empty | */
    FOCUS=2, /* empty | */
    TRACKING=3, /* empty | */
    GET_TEMPERATURE=4, /* empty |return from UAT_MOUNT_CONTROL_ACK|  */
};

//! CTL_POINT_MODE ENUM_END
constexpr auto CTL_POINT_MODE_ENUM_END = 5;

/** @brief mount command type and description */
enum class AITRACK_STATE
{
    IDLE=0, /* empty | */
    SEARCH=1, /* empty | */
    TRACKING=2, /* empty | */
    LOST=3, /* empty | */
};

//! AITRACK_STATE ENUM_END
constexpr auto AITRACK_STATE_ENUM_END = 4;

/** @brief mount command type and description */
enum class AITRACK_SOURCE
{
    IDLE=0, /* empty | */
    VISIBLE=1, /* empty | */
    IR=2, /* empty | */
};

//! AITRACK_SOURCE ENUM_END
constexpr auto AITRACK_SOURCE_ENUM_END = 3;

/** @brief mount command type and description */
enum class STREAM_TYPE
{
    VISIBLE_ONLY=0, /* empty | */
    IR_ONLY=1, /* empty | */
    IR_IN_VISIBLE=2, /* empty | */
    VISIBLE_IN_IR=3, /* empty | */
    VISIBLE_WITH_IR=4, /* empty | */
};

//! STREAM_TYPE ENUM_END
constexpr auto STREAM_TYPE_ENUM_END = 5;

/** @brief Colour Palettes of ir camera */
enum class IR_PALETTES
{
    IRON=0, /* empty | */
    BLACK=1, /* empty | */
    WRITE=2, /* empty | */
    GREY=3, /* empty | */
    RAINBOW=4, /* empty | */
    SEPIA=5, /* empty | */
    NIGHT=6, /* empty | */
    AURORA=7, /* empty | */
    REDHOT=8, /* empty | */
    JUNGLE=9, /* empty | */
    MEDICAL=10, /* empty | */
    GLORY=11, /* empty | */
};

//! IR_PALETTES ENUM_END
constexpr auto IR_PALETTES_ENUM_END = 12;

/** @brief Bitmask of battery state   */
enum class UAT_BATTERY_STATE : uint16_t
{
    STATUS_FLAG_OK=0, /* normal status  | */
    STATUS_POWER_ACTIVE=1, /* mos active | */
    STATUS_POWER_INACTIVE=2, /* mos inactive | */
    STATUS_PRE_ACTIVE=3, /* previous active | */
    STATUS_PRE_EVER=4, /* keep pre active | */
    STATUS_FLAG_CHARGING=5, /* STATUS_FLAG_CHARGING | */
    STATUS_FLAG_CHARGED=6, /* flag chared in charging mode | */
    STATUS_FLAG_TEMP_HOT=7, /* too hot | */
    STATUS_FLAG_TEMP_COLD=8, /* too cold | */
    STATUS_FLAG_OVERLOAD=9, /* safe area violation  | */
};

//! UAT_BATTERY_STATE ENUM_END
constexpr auto UAT_BATTERY_STATE_ENUM_END = 10;

/** @brief mount command type and description */
enum class UAT_MOUNT_CMD : uint16_t
{
    SET_MOUNT_MODE=1, /* set mount mode |Empty| Empty| Empty| Empty| Empty| Empty| Empty|  */
    CTL_MOUNT_ATTITUDE=2, /* mount attitude control |degrees * 10^2 | degrees * 10^2| Empty| Empty| Empty| Empty| Empty|  */
    CTL_MOUNT_RATE=3, /* mount angle speed control  |scale with control input| scale with control input| Empty| Empty| Empty| Empty| Empty|  */
    CAPTURE_CONTROL=4, /* set mount mode |true means camera trigger | Empty| Empty| Empty| Empty| Empty| Empty|  */
    VEDIO_CONTROL=5, /* set mount mode |true means start recording| Empty| Empty| Empty| Empty| Empty| Empty|  */
    CAMERA_ZOOM=6, /*  camera zoom control |0--40 * 10| Empty| Empty| Empty| Empty| Empty| Empty|  */
    IMAGE_SWITCH=7, /* switch ir or visible image |bit[0]:output enable/disable| bit[0]:output enable/disable bit[1:7]:ir_type| reference enum STREAM_TYPE| Empty| Empty| Empty| Empty|  */
    CONTROL_POINT=8, /* point_control |Empty| Empty| Empty| horizontal direction| vertical direction| Empty| Empty|  */
    AIREC_TRACK_CONTROL=9, /* track control |bit[0]:track function enable/disable bit[1]:valid of target id bit[2:7] target id| bit[0]:people; bit[1]:car| enum AITRACK_SOURCE| left-up point of recognize rectangle| left-up point of recognize rectangle| right-down point of recognize rectangle| right-down point of recognize rectangle|  */
    CAMERA_ZOOM_RATE=10, /*  camera zoom control |-100~100| Empty| Empty| Empty| Empty| Empty| Empty|  */
    RECOGNIZE_CONTROL=11, /*  recognize control  |bit[0]:people; bit[1]:car| Empty| Empty| Empty| Empty| Empty| Empty|  */
    CAMERA_TEMPERATURE=12, /*  temperature control   |[0~1]:1:Drop,2:Frame,3:All [2]:1:enable 0:disable| |Drop:x| |Frame:startx|| |Drop:y| |Frame:starty|| |      | |Frame:endx  || |      | |Frame:endx  || Empty| Empty|  */
};

//! UAT_MOUNT_CMD ENUM_END
constexpr auto UAT_MOUNT_CMD_ENUM_END = 13;

/** @brief mount command type and description */
enum class UAT_COMMON_CMD : uint16_t
{
    ARM_LIGHT_CTL=1, /* control arm light |Empty| Empty| Empty| Empty| Empty| Empty| Empty|  */
    BLINK_LIGHT_CTL=2, /* control blink light |Empty| Empty| Empty| Empty| Empty| Empty| Empty|  */
    VISION_DEEP_CTL=3, /* control vision deep distance |Empty| Empty| Empty| Empty| Empty| Empty| Empty|  */
    VISION_OP_CTL=4, /* control optic flow  |Empty| Empty| Empty| Empty| Empty| Empty| Empty|  */
    VISION_PRECLAND_CTL=5, /* control april tag flow  |Empty|  1:apriltag else other tag| Empty| Empty| Empty| Empty| Empty|  */
    FILL_LIGHT_CTL=6, /* control april tag flow  |Empty| scale with hardware| Empty| Empty| Empty| Empty| Empty|  */
    GET_PERIPHERAL_VERSION=7, /* get peripheral version  |type| Empty| Empty| Empty| Empty| Empty| Empty|  */
    IDENTIFY_BREAKPOINT=8, /* from gcs to vehicle,identify get breakpoint   |type| Empty| Empty| Empty| Empty| Empty| Empty|  */
    OFFBOARD_UPGRADE=9, /* force nx recover mode  |type| Empty| Empty| Empty| Empty| Empty| Empty|  */
    SET_LIGHT_SWITCH=10, /* Turn on or off the light  |0: close 1: open| Empty| Empty| Empty| Empty| Empty| Empty|  */
    SET_LIGHT_BRIGHTNESS=11, /* Set light brightness  |brightness range: 0-100| Empty| Empty| Empty| Empty| Empty| Empty|  */
    SET_LIGHT_FLASH=12, /* Turn on or off the flashing state  |0: close 1: open| Empty| Empty| Empty| Empty| Empty| Empty|  */
    POWEROFF_REQUEST=13, /*  power off battery |0: close 1: open| Empty| Empty| Empty| Empty| Empty| Empty|  */
    SET_ARM_THROW=14, /* Execution throw  |throwing hook position: 0~4: One-click toss:0xff| Empty| Empty| Empty| Empty| Empty| Empty|  */
    SET_ARM_HANGER=15, /* lock state  |1: locked 0: unlocked| Empty| Empty| Empty| Empty| Empty| Empty|  */
    ALT_CMD_CTL=16, /* command of ALT Co.Ltd  | 1:force idle| Empty| Empty| Empty| Empty| Empty| Empty|  */
};

//! UAT_COMMON_CMD ENUM_END
constexpr auto UAT_COMMON_CMD_ENUM_END = 17;

/** @brief mount command type and description */
enum class UAT_STATUS_TYPE : uint16_t
{
    TYPE_LIGHT=1, /* device type of light  |bitmask[0]:1=open bitmask[1]:flash active| brightness range: 0-100| Empty| temperature of light invalid="-99.99"| temperature of camera invalid="-99.99"| Empty| Empty|  */
    TYPE_THROW=2, /* device type of light  |1: locked 0: unlocked| throwing hook position: 0~4| 0xc0:stuck| Empty| Empty| Empty| Empty|  */
    DROP_TEMP=3, /*   |Empty| Empty| Empty| Empty| Empty| Empty| Empty|  */
    FRAME_TEMP=4, /*  |Empty| Empty| Empty| Empty| Empty| Empty| Empty|  */
};

//! UAT_STATUS_TYPE ENUM_END
constexpr auto UAT_STATUS_TYPE_ENUM_END = 5;


} // namespace standard
} // namespace mavlink

// MESSAGE DEFINITIONS
#include "./mavlink_msg_uat_mav2uavcan.hpp"
#include "./mavlink_msg_uat_uavcan2mav.hpp"
#include "./mavlink_msg_uat_mount_control.hpp"
#include "./mavlink_msg_uat_mount_control_ack.hpp"
#include "./mavlink_msg_uat_mount_status.hpp"
#include "./mavlink_msg_uat_recognize_status.hpp"
#include "./mavlink_msg_uat_track_status.hpp"
#include "./mavlink_msg_uat_distance_sensor.hpp"
#include "./mavlink_msg_uat_apriltag_sensor.hpp"
#include "./mavlink_msg_uat_common_control.hpp"
#include "./mavlink_msg_uat_offboard_state.hpp"
#include "./mavlink_msg_uat_breakpoint_record.hpp"
#include "./mavlink_msg_uat_camera_status.hpp"
#include "./mavlink_msg_uat_gauss.hpp"
#include "./mavlink_msg_uat_common_status.hpp"
#include "./mavlink_msg_uat_battery_status.hpp"
#include "./mavlink_msg_uat_sys_status.hpp"
#include "./mavlink_msg_uat_upgrade_frame.hpp"
#include "./mavlink_msg_uat_rostest.hpp"
#include "./mavlink_msg_uat_upgrade_cmd.hpp"
#include "./mavlink_msg_uat_peripheral_version.hpp"
#include "./mavlink_msg_uat_apriltag_hil.hpp"
#include "./mavlink_msg_sky_hangar_periphery_info.hpp"

// base include
#include "../common/common.hpp"
