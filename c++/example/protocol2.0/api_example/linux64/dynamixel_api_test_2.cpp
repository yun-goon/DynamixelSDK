#include "dynamixel_api.hpp"  // Uses new Dynamixel API
#include <iostream>
#include <memory>
#include <unistd.h>
#include <termios.h>
#include <stdio.h>

// Default setting
#define DXL_ID1                         1        // Dynamixel ID
#define DXL_ID2                         2        // Dynamixel ID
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
    printf("\n========== Dual Motor Test Menu ==========\n");
    printf("1. Ping both motors\n");
    printf("2. Enable torque (both motors)\n");
    printf("3. Disable torque (both motors)\n");
    printf("4. Set synchronized position (0)\n");
    printf("5. Set synchronized position (2048)\n");
    printf("6. Set synchronized position (4095)\n");
    printf("7. Get present positions\n");
    printf("8. Turn LED ON (both motors)\n");
    printf("9. Turn LED OFF (both motors)\n");
    printf("a. Individual motor control\n");
    printf("b. Synchronized movement demo\n");
    printf("c. Check motor status\n");
    printf("d. Scan all motors\n");
    printf("0. Exit\n");
    printf("=========================================\n");
    printf("Press a key: ");
}

void printIndividualMenu() {
    printf("\n========== Individual Motor Control ==========\n");
    printf("1. Control Motor ID %d only\n", DXL_ID1);
    printf("2. Control Motor ID %d only\n", DXL_ID2);
    printf("0. Back to main menu\n");
    printf("============================================\n");
    printf("Press a key: ");
}

template<typename Func>
void testMotorFunction(const std::unique_ptr<dynamixel::Motor>& motor, const char* function_name, Func func) {
    try {
        auto result = func();
        if (result.isSuccess()) {
            using ResultType = decltype(result.value());
            if constexpr (std::is_same_v<ResultType, void>) {
                printf("Motor ID %d - %s: SUCCESS\n", motor->getID(), function_name);
            } else {
                printf("Motor ID %d - %s: SUCCESS (Value: %d)\n", motor->getID(), function_name, static_cast<int>(result.value()));
            }
        } else {
            auto error = result.error();
            printf("Motor ID %d - %s: FAILED (%s)\n", motor->getID(), function_name, getErrorMessage(error).c_str());
        }
    } catch (const std::logic_error& e) {
        printf("Motor ID %d - %s: EXCEPTION (%s)\n", motor->getID(), function_name, e.what());
    } catch (const std::exception& e) {
        printf("Motor ID %d - %s: UNEXPECTED EXCEPTION (%s)\n", motor->getID(), function_name, e.what());
    }
}

template<typename Func>
void testVoidMotorFunction(const std::unique_ptr<dynamixel::Motor>& motor, const char* function_name, Func func) {
    try {
        auto result = func();
        if (result.isSuccess()) {
            printf("Motor ID %d - %s: SUCCESS\n", motor->getID(), function_name);
        } else {
            auto error = result.error();
            printf("Motor ID %d - %s: FAILED (%s)\n", motor->getID(), function_name, getErrorMessage(error).c_str());
        }
    } catch (const std::logic_error& e) {
        printf("Motor ID %d - %s: EXCEPTION (%s)\n", motor->getID(), function_name, e.what());
    } catch (const std::exception& e) {
        printf("Motor ID %d - %s: UNEXPECTED EXCEPTION (%s)\n", motor->getID(), function_name, e.what());
    }
}

void controlSingleMotor(const std::unique_ptr<dynamixel::Motor>& motor) {
    printf("\n========== Motor ID %d Control ==========\n", motor->getID());
    printf("Model: %s (%d)\n", motor->getModelName().c_str(), motor->getModelNumber());

    int choice;
    while (true) {
        printf("\n--- Motor %d Menu ---\n", motor->getID());
        printf("1. Ping\n2. Enable torque\n3. Disable torque\n");
        printf("4. Set position (1024)\n5. Get position\n");
        printf("6. LED ON\n7. LED OFF\n0. Back\n");
        printf("Choice: ");

        choice = getch() - '0';
        printf("%d\n", choice);

        switch (choice) {
            case 1:
                testMotorFunction(motor, "Ping", [&]() { return motor->ping(); });
                break;
            case 2:
                testVoidMotorFunction(motor, "Enable Torque", [&]() { return motor->enableTorque(); });
                break;
            case 3:
                testVoidMotorFunction(motor, "Disable Torque", [&]() { return motor->disableTorque(); });
                break;
            case 4:
                testVoidMotorFunction(motor, "Set Position", [&]() { return motor->setGoalPosition(1024); });
                break;
            case 5:
                testMotorFunction(motor, "Get Position", [&]() { return motor->getPresentPosition(); });
                break;
            case 6:
                testVoidMotorFunction(motor, "LED ON", [&]() { return motor->LEDOn(); });
                break;
            case 7:
                testVoidMotorFunction(motor, "LED OFF", [&]() { return motor->LEDOff(); });
                break;
            case 0:
                return;
            default:
                printf("Invalid choice!\n");
                break;
        }
    }
}

void synchronizedMovementDemo(std::vector<std::unique_ptr<dynamixel::Motor>>& motors) {
    printf("\n========== Synchronized Movement Demo ==========\n");

    // Enable torque for both motors
    printf("Enabling torque for both motors...\n");
    for (auto& motor : motors) {
        testVoidMotorFunction(motor, "Enable Torque", [&]() { return motor->enableTorque(); });
    }

    usleep(500000); // Wait 0.5 seconds

    // Synchronized movements
    uint32_t positions[] = {0, 1024, 2048, 3072, 4095, 2048};
    int num_positions = sizeof(positions) / sizeof(positions[0]);

    for (int i = 0; i < num_positions; i++) {
        printf("\nMoving both motors to position %d...\n", positions[i]);

        // Set goal position for both motors simultaneously
        for (auto& motor : motors) {
            testVoidMotorFunction(motor, "Set Position", [&]() {
                return motor->setGoalPosition(positions[i]);
            });
        }

        usleep(1500000); // Wait 1.5 seconds for movement

        // Check positions
        printf("Current positions:\n");
        for (auto& motor : motors) {
            testMotorFunction(motor, "Get Position", [&]() {
                return motor->getPresentPosition();
            });
        }
    }

    // Disable torque for both motors
    printf("\nDisabling torque for both motors...\n");
    for (auto& motor : motors) {
        testVoidMotorFunction(motor, "Disable Torque", [&]() { return motor->disableTorque(); });
    }

    printf("Synchronized movement demo completed!\n");
}

int main() {
    printf("========== Dual Dynamixel API Test ==========\n");
    printf("Device: %s\n", DEVICENAME);
    printf("Baudrate: %d\n", BAUDRATE);
    printf("Motor IDs: %d, %d\n", DXL_ID1, DXL_ID2);
    printf("===========================================\n");

    try {
        dynamixel::Connector connector(DEVICENAME, 2.0f, BAUDRATE);
        auto motors = connector.findMotors(DXL_ID1, DXL_ID2);

        printf("Found %zu motor(s):\n", motors.size());
        for (const auto& motor : motors) {
            printf("- ID: %d, Model: %s (%d)\n",
                   motor->getID(),
                   motor->getModelName().c_str(),
                   motor->getModelNumber());
        }

        if (motors.empty()) {
            printf("No motors found! Please check connections.\n");
            return -1;
        }

        int choice;
        while (true) {
            printMenu();
            choice = getch();
            printf("%c\n", choice);

            switch (choice) {
                case '1': // Ping both motors
                    printf("\nPinging both motors...\n");
                    for (auto& motor : motors) {
                        testMotorFunction(motor, "Ping", [&]() { return motor->ping(); });
                    }
                    break;

                case '2': // Enable torque (both motors)
                    printf("\nEnabling torque for both motors...\n");
                    for (auto& motor : motors) {
                        testVoidMotorFunction(motor, "Enable Torque", [&]() { return motor->enableTorque(); });
                    }
                    break;

                case '3': // Disable torque (both motors)
                    printf("\nDisabling torque for both motors...\n");
                    for (auto& motor : motors) {
                        testVoidMotorFunction(motor, "Disable Torque", [&]() { return motor->disableTorque(); });
                    }
                    break;

                case '4': // Set synchronized position (0)
                    printf("\nSetting position 0 for both motors...\n");
                    for (auto& motor : motors) {
                        testVoidMotorFunction(motor, "Set Position", [&]() { return motor->setGoalPosition(0); });
                    }
                    break;

                case '5': // Set synchronized position (2048)
                    printf("\nSetting position 2048 for both motors...\n");
                    for (auto& motor : motors) {
                        testVoidMotorFunction(motor, "Set Position", [&]() { return motor->setGoalPosition(2048); });
                    }
                    break;

                case '6': // Set synchronized position (4095)
                    printf("\nSetting position 4095 for both motors...\n");
                    for (auto& motor : motors) {
                        testVoidMotorFunction(motor, "Set Position", [&]() { return motor->setGoalPosition(4095); });
                    }
                    break;

                case '7': // Get present positions
                    printf("\nReading present positions...\n");
                    for (auto& motor : motors) {
                        testMotorFunction(motor, "Get Position", [&]() { return motor->getPresentPosition(); });
                    }
                    break;

                case '8': // Turn LED ON (both motors)
                    printf("\nTurning LED ON for both motors...\n");
                    for (auto& motor : motors) {
                        testVoidMotorFunction(motor, "LED ON", [&]() { return motor->LEDOn(); });
                    }
                    break;

                case '9': // Turn LED OFF (both motors)
                    printf("\nTurning LED OFF for both motors...\n");
                    for (auto& motor : motors) {
                        testVoidMotorFunction(motor, "LED OFF", [&]() { return motor->LEDOff(); });
                    }
                    break;

                case 'a': // Individual motor control
                    printIndividualMenu();
                    choice = getch() - '0';
                    printf("%d\n", choice);
                    if (choice == 1 && motors.size() >= 1) {
                        controlSingleMotor(motors[0]);
                    } else if (choice == 2 && motors.size() >= 2) {
                        controlSingleMotor(motors[1]);
                    } else if (choice != 0) {
                        printf("Invalid choice or motor not available!\n");
                    }
                    break;

                case 'b': // Synchronized movement demo
                    synchronizedMovementDemo(motors);
                    break;

                case 'c': // Check motor status
                    printf("\nChecking motor status...\n");
                    for (auto& motor : motors) {
                        printf("\n--- Motor ID %d Status ---\n", motor->getID());
                        testMotorFunction(motor, "Present Position", [&]() { return motor->getPresentPosition(); });
                        testMotorFunction(motor, "Present Velocity", [&]() { return motor->getPresentVelocity(); });
                        // Note: getTorqueEnable and getLED methods might not be available
                        printf("Model: %s (%d)\n", motor->getModelName().c_str(), motor->getModelNumber());
                    }
                    break;

                case 'd': // Scan all motors
                    printf("\nScanning for all motors...\n");
                    {
                        auto all_motors = connector.findMotors(0, 10);
                        printf("Found %zu motor(s) in scan:\n", all_motors.size());
                        for (const auto& motor : all_motors) {
                            printf("- ID: %d, Model: %s (%d)\n",
                                   motor->getID(),
                                   motor->getModelName().c_str(),
                                   motor->getModelNumber());
                        }
                    }
                    break;

                case '0': // Exit
                    printf("\nExiting...\n");
                    return 0;

                default:
                    printf("\nInvalid choice! Please try again.\n");
                    break;
            }

            printf("\nPress any key to continue...\n");
            getch();
        }

    } catch (const std::exception& e) {
        printf("Error: %s\n", e.what());
        return -1;
    }

    return 0;
}

