#include "../firmware/src/modbus.hpp"
#include <cstdio>
#include <map>
#include <string>
using namespace modbus;

enum ModbusResponseType {
    MODBUS_RESPONSE_TYPE_WRITE = 0x10,
    MODBUS_RESPONSE_TYPE_READ = 0x03,
};

void printHex(const uint8_t* data, uint16_t length) {
    printf("cmd: ");
    while(length--) {
        printf("%02X ", *data++);
    }
    printf("\n");
}

void testBasicCommands(uint8_t device_id) {
    ModbusMotorController ctrl(device_id);
    
    printf("\n=== Testing Device 0x%02X ===\n", device_id);
    
    // 测试使能命令
    printf("%18s", "Enable command: "); // 右对齐，宽度16
    printHex(ctrl.enableMotor(true), 11);
   
    // 测试失能命令
    printf("%18s", "Disable command: ");
    printHex(ctrl.enableMotor(false), 11);

    // 测试多段位置使能命令
    printf("%18s", "Multi enable: ");
    printHex(ctrl.enableMultiPosition(true), 11);

    // 测试多段位置失能命令
    printf("%18s", "Multi disable: ");
    printHex(ctrl.enableMultiPosition(false), 11);

    // 测试急停命令
    printf("%18s", "Emergency stop: ");
    printHex(ctrl.emergencyStop(true), 11);
    
    // 测试位置设置0
    // printf("%18s", "Set pos 0x00: \r\n");
    // auto cmd_pair_0 = ctrl.setPosition(0x00);
    // printf("%18s", "CMD1: ");
    // printHex(cmd_pair_0.first, 11);
    // printf("%18s", "CMD2: ");
    // printHex(cmd_pair_0.second, 11);

    // // 测试位置设置1
    // printf("%18s", "Set pos 0x01: \r\n");
    // auto cmd_pair_1 = ctrl.setPosition(0x01);
    // printf("%18s", "CMD1: ");
    // printHex(cmd_pair_1.first, 11);
    // printf("%18s", "CMD2: ");
    // printHex(cmd_pair_1.second, 11);

    // // 测试位置设置2
    // printf("%18s", "Set pos 0x02: \r\n");
    // auto cmd_pair_2 = ctrl.setPosition(0x02);
    // printf("%18s", "CMD1: ");
    // printHex(cmd_pair_2.first, 11);
    // printf("%18s", "CMD2: ");
    // printHex(cmd_pair_2.second, 11);

    // // 测试位置设置3
    // printf("%18s", "Set pos 0x03: \r\n");
    // auto cmd_pair_3 = ctrl.setPosition(0x03);
    // printf("%18s", "CMD1: ");
    // printHex(cmd_pair_3.first, 11);
    // printf("%18s", "CMD2: ");
    // printHex(cmd_pair_3.second, 11);
}

// void testReadCommands(uint8_t device_id) {
    // ModbusMotorController ctrl(device_id);
    // printf("\n=== Testing Device 0x%02X ===\n", device_id);

    // // 测试读取位置命令
    // printf("%18s", "Read enable: ");
    // printHex(ctrl.getEnableStatus(), 8);

    // // 测试读取位置命令
    // printf("%18s", "Read emergency: ");
    // printHex(ctrl.getEmergencyStatus(), 8);

    // // 测试读取位置命令
    // printf("%18s", "Read encoder: ");
    // printHex(ctrl.getEncoder(), 8);
// }   

void testParseResponse(uint8_t* response, uint16_t length) {

    CmdTYPE response_type = parseResponse(response, length);
    printf("Response type: 0x%02X\n\n", response_type);
}

int main() {
    // 测试不同设备ID
    // testBasicCommands(0x01);
    // testBasicCommands(0x02);
    // 定义电机字典（ID到名称的映射）

    // std::map<uint8_t, std::string> motor_dict = {
    //     {0x01, "主电机"},
    //     {0x02, "副电机A"},
    //     {0x03, "副电机B"},
    //     {0x04, "备用电机"}
    // };

    // testReadCommands(0x01);
    // testReadCommands(0x02);

    // uint8_t response[] = {0x01, 0x03, 0x02, 0x01, 0x02, 0xB8, 0x44};
    // testParseResponse(response, sizeof(response));
    // uint8_t response2[] = {0x01, 0x10, 0x03, 0x03, 0x00, 0x01, 0xF1, 0x8D};
    // testParseResponse(response2, sizeof(response2));
    // uint8_t response3[] = {0x01, 0x03, 0x04, 0x75, 0x2F, 0x00, 0x00, 0xD1, 0xF6};
    // testParseResponse(response3, sizeof(response3));

    uint8_t data[2] = {0x00, 0x01};
    const uint8_t* cmd = writeCommand(0x01, 0x0303, 1, 2, data);
    printHex(cmd, 11);

    // uint16_t i = 16;
    // uint16_t j = 256;
    // printf("i: H %02X  L %02X\n", i >> 8, i & 0xFF);
    // printf("j: H %02X  L %02X\n", j >> 8, j & 0xFF);
    
    return 0;
}