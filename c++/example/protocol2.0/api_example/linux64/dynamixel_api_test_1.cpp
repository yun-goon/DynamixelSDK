// /*******************************************************************************
// * Copyright 2017 ROBOTIS CO., LTD.
// *
// * Licensed under the Apache License, Version 2.0 (the "License");
// * you may not use this file except in compliance with the License.
// * You may obtain a copy of the License at
// *
// *     http://www.apache.org/licenses/LICENSE-2.0
// *
// * Unless required by applicable law or agreed to in writing, software
// * distributed under the License is distributed on an "AS IS" BASIS,
// * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// * See the License for the specific language governing permissions and
// * limitations under the License.
// *******************************************************************************/

// /*******************************************************************************
// ************************  Dynamixel API Test Example  ************************
// * Required Environment to run this example :
// *   - Protocol 2.0 supported DYNAMIXEL(X, P, PRO/PRO(A), MX 2.0 series)
// *   - DYNAMIXEL Starter Set (U2D2, U2D2 PHB, 12V SMPS)
// * How to use the example :
// *   - Build and Run from linux64 directory
// *   - Connect Dynamixel with ID 1 to U2D2
// *   - Set proper device name in DEVICENAME constant
// * Author: GitHub Copilot
// *******************************************************************************/

// #include <fcntl.h>
// #include <termios.h>
// #include <unistd.h>
// #include <stdlib.h>
// #include <stdio.h>
// #include <iostream>
// #include <vector>
// #include <memory>

// #include "dynamixel_sdk.h"  // Uses DYNAMIXEL SDK library
// #include "dynamixel_api.hpp"  // Uses new Dynamixel API

// // Control table address for Protocol 2.0
// #define ADDR_TORQUE_ENABLE          64
// #define ADDR_GOAL_POSITION          116
// #define ADDR_PRESENT_POSITION       132
// #define ADDR_LED                    65

// // Protocol version
// #define PROTOCOL_VERSION                2.0

// // Default setting
// #define DXL_ID                          1        // Dynamixel ID
// #define BAUDRATE                        1000000
// #define DEVICENAME                      "/dev/ttyUSB0"   // Check which port is being used on your controller

// #define TORQUE_ENABLE                   1
// #define TORQUE_DISABLE                  0
// #define DXL_MINIMUM_POSITION_VALUE      0         // Refer to the Minimum Position Limit of product eManual
// #define DXL_MAXIMUM_POSITION_VALUE      4095      // Refer to the Maximum Position Limit of product eManual

// int getch()
// {
//   struct termios oldt, newt;
//   int ch;
//   tcgetattr(STDIN_FILENO, &oldt);
//   newt = oldt;
//   newt.c_lflag &= ~(ICANON | ECHO);
//   tcsetattr(STDIN_FILENO, TCSANOW, &newt);
//   ch = getchar();
//   tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
//   return ch;
// }

// // Original SDK API Test Class
// class DynamixelOriginalAPITest {
// private:
//     dynamixel::PortHandler* port_handler_;
//     dynamixel::PacketHandler* packet_handler_;
//     uint8_t dxl_id_;

// public:
//     DynamixelOriginalAPITest(const char* device_name, int baudrate, uint8_t dxl_id)
//         : dxl_id_(dxl_id) {
//         port_handler_ = dynamixel::PortHandler::getPortHandler(device_name);
//         packet_handler_ = dynamixel::PacketHandler::getPacketHandler(PROTOCOL_VERSION);
//     }

//     ~DynamixelOriginalAPITest() {
//         if (port_handler_) {
//             port_handler_->closePort();
//         }
//     }

//     bool initialize() {
//         if (!port_handler_->openPort()) {
//             printf("Failed to open the port!\n");
//             return false;
//         }
//         printf("Succeeded to open the port!\n");

//         if (!port_handler_->setBaudRate(BAUDRATE)) {
//             printf("Failed to change the baudrate!\n");
//             return false;
//         }
//         printf("Succeeded to change the baudrate!\n");
//         return true;
//     }

//     bool ping() {
//         uint8_t dxl_error = 0;
//         uint16_t dxl_model_number;

//         int dxl_comm_result = packet_handler_->ping(port_handler_, dxl_id_, &dxl_model_number, &dxl_error);
//         if (dxl_comm_result != COMM_SUCCESS) {
//             printf("Ping failed: %s\n", packet_handler_->getTxRxResult(dxl_comm_result));
//             return false;
//         } else if (dxl_error != 0) {
//             printf("Ping error: %s\n", packet_handler_->getRxPacketError(dxl_error));
//             return false;
//         }

//         printf("Ping successful! Dynamixel model number: %d\n", dxl_model_number);
//         return true;
//     }

//     bool enableTorque() {
//         uint8_t dxl_error = 0;
//         int dxl_comm_result = packet_handler_->write1ByteTxRx(port_handler_, dxl_id_, ADDR_TORQUE_ENABLE, TORQUE_ENABLE, &dxl_error);
//         if (dxl_comm_result != COMM_SUCCESS || dxl_error != 0) {
//             printf("Failed to enable torque\n");
//             return false;
//         }
//         printf("Torque enabled!\n");
//         return true;
//     }

//     bool disableTorque() {
//         uint8_t dxl_error = 0;
//         int dxl_comm_result = packet_handler_->write1ByteTxRx(port_handler_, dxl_id_, ADDR_TORQUE_ENABLE, TORQUE_DISABLE, &dxl_error);
//         if (dxl_comm_result != COMM_SUCCESS || dxl_error != 0) {
//             printf("Failed to disable torque\n");
//             return false;
//         }
//         printf("Torque disabled!\n");
//         return true;
//     }

//     bool setGoalPosition(uint32_t position) {
//         uint8_t dxl_error = 0;
//         int dxl_comm_result = packet_handler_->write4ByteTxRx(port_handler_, dxl_id_, ADDR_GOAL_POSITION, position, &dxl_error);
//         if (dxl_comm_result != COMM_SUCCESS || dxl_error != 0) {
//             printf("Failed to set goal position\n");
//             return false;
//         }
//         printf("Goal position set to: %d\n", position);
//         return true;
//     }

//     uint32_t getPresentPosition() {
//         uint8_t dxl_error = 0;
//         uint32_t dxl_present_position = 0;
//         int dxl_comm_result = packet_handler_->read4ByteTxRx(port_handler_, dxl_id_, ADDR_PRESENT_POSITION, &dxl_present_position, &dxl_error);
//         if (dxl_comm_result != COMM_SUCCESS || dxl_error != 0) {
//             printf("Failed to get present position\n");
//             return 0;
//         }
//         return dxl_present_position;
//     }

//     bool setLED(uint8_t value) {
//         uint8_t dxl_error = 0;
//         int dxl_comm_result = packet_handler_->write1ByteTxRx(port_handler_, dxl_id_, ADDR_LED, value, &dxl_error);
//         if (dxl_comm_result != COMM_SUCCESS || dxl_error != 0) {
//             printf("Failed to set LED\n");
//             return false;
//         }
//         printf("LED set to: %s\n", value ? "ON" : "OFF");
//         return true;
//     }
// };

// // New Dynamixel API Test Class
// class DynamixelNewAPITest {
// private:
//     std::unique_ptr<dynamixel::Connector> connector_;
//     std::unique_ptr<dynamixel::Motor> motor_;
//     uint8_t dxl_id_;

// public:
//     DynamixelNewAPITest(const char* device_name, int baudrate, uint8_t dxl_id)
//         : dxl_id_(dxl_id) {
//         try {
//             connector_ = std::make_unique<dynamixel::Connector>(device_name, 2.0f, baudrate);
//             printf("Successfully initialized new Dynamixel API connector!\n");
//         } catch (const std::exception& e) {
//             printf("Failed to initialize connector: %s\n", e.what());
//             throw;
//         }
//     }

//     bool connectMotor() {
//         try {
//             motor_ = connector_->getMotor(dxl_id_);
//             printf("Successfully connected to motor ID %d\n", dxl_id_);
//             printf("Model: %s (Number: %d)\n", motor_->getModelName().c_str(), motor_->getModelNumber());
//             return true;
//         } catch (const std::exception& e) {
//             printf("Failed to connect to motor: %s\n", e.what());
//             return false;
//         }
//     }

//     bool ping() {
//         if (!motor_) {
//             printf("Motor not connected!\n");
//             return false;
//         }

//         auto result = motor_->ping();
//         if (result.isSuccess()) {
//             printf("Ping successful! Model number: %d\n", result.value());
//             return true;
//         } else {
//             printf("Ping failed!\n");
//             return false;
//         }
//     }

//     bool enableTorque() {
//         if (!motor_) {
//             printf("Motor not connected!\n");
//             return false;
//         }

//         auto result = motor_->enableTorque();
//         if (result.isSuccess()) {
//             printf("Torque enabled successfully!\n");
//             return true;
//         } else {
//             printf("Failed to enable torque!\n");
//             return false;
//         }
//     }

//     bool disableTorque() {
//         if (!motor_) {
//             printf("Motor not connected!\n");
//             return false;
//         }

//         auto result = motor_->disableTorque();
//         if (result.isSuccess()) {
//             printf("Torque disabled successfully!\n");
//             return true;
//         } else {
//             printf("Failed to disable torque!\n");
//             return false;
//         }
//     }

//     bool setGoalPosition(uint32_t position) {
//         if (!motor_) {
//             printf("Motor not connected!\n");
//             return false;
//         }

//         auto result = motor_->setGoalPosition(position);
//         if (result.isSuccess()) {
//             printf("Goal position set to: %d\n", position);
//             return true;
//         } else {
//             printf("Failed to set goal position!\n");
//             return false;
//         }
//     }

//     int32_t getPresentPosition() {
//         if (!motor_) {
//             printf("Motor not connected!\n");
//             return 0;
//         }

//         auto result = motor_->getPresentPosition();
//         if (result.isSuccess()) {
//             return result.value();
//         } else {
//             printf("Failed to get present position!\n");
//             return 0;
//         }
//     }

//     bool setLEDOn() {
//         if (!motor_) {
//             printf("Motor not connected!\n");
//             return false;
//         }

//         auto result = motor_->LEDOn();
//         if (result.isSuccess()) {
//             printf("LED turned ON!\n");
//             return true;
//         } else {
//             printf("Failed to turn LED ON!\n");
//             return false;
//         }
//     }

//     bool setLEDOff() {
//         if (!motor_) {
//             printf("Motor not connected!\n");
//             return false;
//         }

//         auto result = motor_->LEDOff();
//         if (result.isSuccess()) {
//             printf("LED turned OFF!\n");
//             return true;
//         } else {
//             printf("Failed to turn LED OFF!\n");
//             return false;
//         }
//     }

//     void scanAllMotors() {
//         printf("Scanning for all motors (ID 0-10)...\n");
//         auto motors = connector_->getAllMotors(0, 10);
//         printf("Found %zu motor(s):\n", motors.size());

//         for (const auto& motor : motors) {
//             printf("- ID: %d, Model: %s (%d)\n",
//                    motor->getID(),
//                    motor->getModelName().c_str(),
//                    motor->getModelNumber());
//         }
//     }
// };

// void testOriginalAPI() {
//     printf("\n========== Testing Original SDK API ==========\n");

//     DynamixelOriginalAPITest original_test(DEVICENAME, BAUDRATE, DXL_ID);

//     if (!original_test.initialize()) {
//         printf("Failed to initialize original SDK!\n");
//         return;
//     }

//     printf("\n1. Testing ping...\n");
//     original_test.ping();

//     printf("\n2. Testing torque enable...\n");
//     original_test.enableTorque();

//     printf("\n3. Testing position control...\n");
//     original_test.setGoalPosition(2048);

//     usleep(1000000); // Wait 1 second

//     printf("\n4. Testing position read...\n");
//     uint32_t pos = original_test.getPresentPosition();
//     printf("Current position: %d\n", pos);

//     printf("\n5. Testing LED control...\n");
//     original_test.setLED(1);
//     usleep(500000);
//     original_test.setLED(0);

//     printf("\n6. Testing torque disable...\n");
//     original_test.disableTorque();

//     printf("Original API test completed!\n");
// }

// void testNewAPI() {
//     printf("\n========== Testing New Dynamixel API ==========\n");

//     try {
//         DynamixelNewAPITest new_test(DEVICENAME, BAUDRATE, DXL_ID);

//         printf("\n1. Testing motor connection...\n");
//         if (!new_test.connectMotor()) {
//             printf("Failed to connect to motor!\n");
//             return;
//         }

//         printf("\n2. Testing ping...\n");
//         new_test.ping();

//         printf("\n3. Testing torque enable...\n");
//         new_test.enableTorque();

//         printf("\n4. Testing position control...\n");
//         new_test.setGoalPosition(1024);

//         usleep(1000000); // Wait 1 second

//         printf("\n5. Testing position read...\n");
//         int32_t pos = new_test.getPresentPosition();
//         printf("Current position: %d\n", pos);

//         printf("\n6. Testing LED control...\n");
//         new_test.setLEDOn();
//         usleep(500000);
//         new_test.setLEDOff();

//         printf("\n7. Testing motor scan...\n");
//         new_test.scanAllMotors();

//         printf("\n8. Testing torque disable...\n");
//         new_test.disableTorque();

//         printf("New API test completed!\n");

//     } catch (const std::exception& e) {
//         printf("Failed to test new API: %s\n", e.what());
//     }
// }

// void printMainMenu() {
//     printf("\n========== Dynamixel API Test Menu ==========\n");
//     printf("1. Test Original SDK API\n");
//     printf("2. Test New Dynamixel API\n");
//     printf("3. Test Both APIs\n");
//     printf("0. Exit\n");
//     printf("============================================\n");
//     printf("Press a key: ");
// }

// int main() {
//     printf("========== Dynamixel API Test Example ==========\n");
//     printf("Device: %s\n", DEVICENAME);
//     printf("Baudrate: %d\n", BAUDRATE);
//     printf("Dynamixel ID: %d\n", DXL_ID);
//     printf("===============================================\n");

//     int choice;
//     while (true) {
//         printMainMenu();
//         choice = getch() - '0';

//         switch (choice) {
//         case 1:
//             testOriginalAPI();
//             break;

//         case 2:
//             testNewAPI();
//             break;

//         case 3:
//             printf("\nTesting both APIs...\n");
//             testOriginalAPI();
//             printf("\n");
//             testNewAPI();
//             break;

//         case 0:
//             printf("\nExiting...\n");
//             return 0;

//         default:
//             printf("\nInvalid choice! Please try again.\n");
//             break;
//         }

//         printf("\nPress any key to continue...\n");
//         getch();
//     }

//     return 0;
// }

#include "dynamixel_api.hpp"  // Uses new Dynamixel API
#include <iostream>
#include <memory>
#include <unistd.h>
#include <termios.h>
#include <stdio.h>

// Default setting
#define DXL_ID                          1        // Dynamixel ID
#define BAUDRATE                        1000000
#define DEVICENAME                      "/dev/ttyUSB0"   // Check which port is being used on your controller

int getch()
{
  struct termios oldt, newt;
  int ch;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  ch = getchar();
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  return ch;
}

void printMenu() {
    printf("\n========== Dynamixel API Test Menu ==========\n");
    printf("1. Ping motor\n");
    printf("2. Enable torque\n");
    printf("3. Disable torque\n");
    printf("4. Set goal position (0)\n");
    printf("5. Set goal position (2048)\n");
    printf("6. Set goal position (4095)\n");
    printf("7. Get present position\n");
    printf("8. Get present velocity\n");
    printf("9. Turn LED ON\n");
    printf("a. Turn LED OFF\n");
    printf("b. Check torque status\n");
    printf("c. Check LED status\n");
    printf("d. Set position control mode\n");
    printf("e. Set velocity control mode\n");
    printf("f. Set goal velocity (100)\n");
    printf("g. Get motor limits\n");
    printf("h. Scan all motors\n");
    printf("i. Change ID to 2\n");
    printf("j. Reboot motor\n");
    printf("0. Exit\n");
    printf("============================================\n");
    printf("Press a key: ");
}

int main() {
    printf("========== Dynamixel Motor API Test ==========\n");
    printf("Device: %s\n", DEVICENAME);
    printf("Baudrate: %d\n", BAUDRATE);
    printf("Dynamixel ID: %d\n", DXL_ID);
    printf("=============================================\n");

    try {
        // Initialize connector
        dynamixel::Connector connector(DEVICENAME, 2.0f, BAUDRATE);
        printf("Connector initialized successfully!\n");

        // Get motor object
        auto motor = connector.getMotor(DXL_ID);
        printf("Motor connected - ID: %d, Model: %s (%d)\n",
               motor->getID(), motor->getModelName().c_str(), motor->getModelNumber());


        int choice;
        while (true) {
            printMenu();
            choice = getch();

            switch (choice) {
            case '1': {
                printf("\nPinging motor...\n");
                auto result = motor->ping();
                if (result.isSuccess()) {
                    printf("Ping successful! Model number: %d\n", result.value());
                } else {
                    printf("Ping failed!\n");
                }
                break;
            }

            case '2': {
                printf("\nEnabling torque...\n");
                auto result = motor->enableTorque();
                if (result.isSuccess()) {
                    printf("Torque enabled successfully!\n");
                } else {
                    printf("Failed to enable torque!\n");
                }
                break;
            }

            case '3': {
                printf("\nDisabling torque...\n");
                auto result = motor->disableTorque();
                if (result.isSuccess()) {
                    printf("Torque disabled successfully!\n");
                } else {
                    printf("Failed to disable torque!\n");
                }
                break;
            }

            case '4': {
                printf("\nSetting goal position to 0...\n");
                auto result = motor->setGoalPosition(0);
                if (result.isSuccess()) {
                    printf("Goal position set to 0!\n");
                } else {
                    printf("Failed to set goal position!\n");
                }
                break;
            }

            case '5': {
                printf("\nSetting goal position to 2048...\n");
                auto result = motor->setGoalPosition(2048);
                if (result.isSuccess()) {
                    printf("Goal position set to 2048!\n");
                } else {
                    printf("Failed to set goal position!\n");
                }
                break;
            }

            case '6': {
                printf("\nSetting goal position to 4095...\n");
                auto result = motor->setGoalPosition(4095);
                if (result.isSuccess()) {
                    printf("Goal position set to 4095!\n");
                } else {
                    printf("Failed to set goal position!\n");
                }
                break;
            }

            case '7': {
                printf("\nGetting present position...\n");
                auto result = motor->getPresentPosition();
                if (result.isSuccess()) {
                    printf("Present position: %d\n", result.value());
                } else {
                    printf("Failed to get present position!\n");
                }
                break;
            }

            case '8': {
                printf("\nGetting present velocity...\n");
                auto result = motor->getPresentVelocity();
                if (result.isSuccess()) {
                    printf("Present velocity: %d\n", result.value());
                } else {
                    printf("Failed to get present velocity!\n");
                }
                break;
            }

            case '9': {
                printf("\nTurning LED ON...\n");
                auto result = motor->LEDOn();
                if (result.isSuccess()) {
                    printf("LED turned ON!\n");
                } else {
                    printf("Failed to turn LED ON!\n");
                }
                break;
            }

            case 'a':
            case 'A': {
                printf("\nTurning LED OFF...\n");
                auto result = motor->LEDOff();
                if (result.isSuccess()) {
                    printf("LED turned OFF!\n");
                } else {
                    printf("Failed to turn LED OFF!\n");
                }
                break;
            }

            case 'b':
            case 'B': {
                printf("\nChecking torque status...\n");
                auto result = motor->isTorqueOn();
                if (result.isSuccess()) {
                    printf("Torque status: %s\n", result.value() ? "ON" : "OFF");
                } else {
                    printf("Failed to check torque status!\n");
                }
                break;
            }

            case 'c':
            case 'C': {
                printf("\nChecking LED status...\n");
                auto result = motor->isLEDOn();
                if (result.isSuccess()) {
                    printf("LED status: %s\n", result.value() ? "ON" : "OFF");
                } else {
                    printf("Failed to check LED status!\n");
                }
                break;
            }

            case 'd':
            case 'D': {
                printf("\nSetting position control mode...\n");
                auto result = motor->setPositionControlMode();
                if (result.isSuccess()) {
                    printf("Position control mode set!\n");
                } else {
                    printf("Failed to set position control mode!\n");
                }
                break;
            }

            case 'e':
            case 'E': {
                printf("\nSetting velocity control mode...\n");
                auto result = motor->setVelocityControlMode();
                if (result.isSuccess()) {
                    printf("Velocity control mode set!\n");
                } else {
                    printf("Failed to set velocity control mode!\n");
                }
                break;
            }

            case 'f':
            case 'F': {
                printf("\nSetting goal velocity to 100...\n");
                auto result = motor->setGoalVelocity(100);
                if (result.isSuccess()) {
                    printf("Goal velocity set to 100!\n");
                } else {
                    printf("Failed to set goal velocity!\n");
                }
                break;
            }

            case 'g':
            case 'G': {
                printf("\nGetting motor limits...\n");
                auto max_pos = motor->getMaxPositionLimit();
                auto min_pos = motor->getMinPositionLimit();
                auto vel_limit = motor->getVelocityLimit();

                printf("Motor Limits:\n");
                if (max_pos.isSuccess()) {
                    printf("  Max Position: %u\n", max_pos.value());
                } else {
                    printf("  Max Position: N/A\n");
                }

                if (min_pos.isSuccess()) {
                    printf("  Min Position: %u\n", min_pos.value());
                } else {
                    printf("  Min Position: N/A\n");
                }

                if (vel_limit.isSuccess()) {
                    printf("  Velocity Limit: %u\n", vel_limit.value());
                } else {
                    printf("  Velocity Limit: N/A\n");
                }
                break;
            }

            // case 'h':
            // case 'H': {
            //     printf("\nScanning for motors (ID 0-10)...\n");
            //     auto motors = connector.getAllMotors(0, 10);
            //     printf("Found %zu motor(s):\n", motors.size());

            //     for (const auto& found_motor : motors) {
            //         printf("  - ID: %d, Model: %s (%d)\n",
            //                found_motor->getID(),
            //                found_motor->getModelName().c_str(),
            //                found_motor->getModelNumber());
            //     }
            //     break;
            // }

            case 'i':
            case 'I': {
                printf("\nChanging motor ID to 2...\n");
                auto result = motor->changeID(2);
                if (result.isSuccess()) {
                    printf("Motor ID changed to 2! (Note: Motor object ID updated)\n");
                } else {
                    printf("Failed to change motor ID!\n");
                }
                break;
            }

            case 'j':
            case 'J': {
                printf("\nRebooting motor...\n");
                auto result = motor->reboot();
                if (result.isSuccess()) {
                    printf("Motor rebooted successfully!\n");
                    printf("Note: You may need to reconnect after reboot.\n");
                } else {
                    printf("Failed to reboot motor!\n");
                }
                break;
            }

            case '0': {
                printf("\nDisabling torque and exiting...\n");
                motor->disableTorque();
                return 0;
            }

            default:
                printf("\nInvalid choice! Please try again.\n");
                break;
            }

            printf("\nPress any key to continue...\n");
            getch();
        }

    } catch (const std::exception& e) {
        printf("Error: %s\n", e.what());
        printf("Press any key to exit...\n");
        getch();
        return -1;
    }

    return 0;
}
