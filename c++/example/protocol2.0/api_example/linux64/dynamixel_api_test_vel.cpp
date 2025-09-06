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

void printVelocityInfo(const std::unique_ptr<dynamixel::Motor>& motor) {
    auto vel_result = motor->getPresentVelocity();
    auto pos_result = motor->getPresentPosition();
    
    if (vel_result.isSuccess() && pos_result.isSuccess()) {
        printf("Motor ID %d - Velocity: %6d, Position: %6d\n", 
               motor->getID(), vel_result.value(), pos_result.value());
    } else {
        printf("Motor ID %d - Failed to read data\n", motor->getID());
    }
}

void setVelocityMode(const std::unique_ptr<dynamixel::Motor>& motor) {
    printf("Setting Motor ID %d to velocity control mode...\n", motor->getID());
    
    // Disable torque first
    auto disable_result = motor->disableTorque();
    if (!disable_result.isSuccess()) {
        printf("Failed to disable torque for Motor ID %d\n", motor->getID());
        return;
    }
    
    // Set velocity control mode
    auto mode_result = motor->setVelocityControlMode();
    if (!mode_result.isSuccess()) {
        printf("Failed to set velocity mode for Motor ID %d\n", motor->getID());
        return;
    }
    
    // Enable torque
    auto enable_result = motor->enableTorque();
    if (!enable_result.isSuccess()) {
        printf("Failed to enable torque for Motor ID %d\n", motor->getID());
        return;
    }
    
    printf("Motor ID %d successfully set to velocity control mode\n", motor->getID());
}

void printMenu() {
    printf("\n========== Velocity Control Menu ==========\n");
    printf("1. Set velocity +50\n");
    printf("2. Set velocity +100\n");
    printf("3. Set velocity +200\n");
    printf("4. Set velocity -50\n");
    printf("5. Set velocity -100\n");
    printf("6. Set velocity -200\n");
    printf("7. Stop motors (velocity 0)\n");
    printf("8. Real-time monitoring (5 seconds)\n");
    printf("9. Custom velocity input\n");
    printf("0. Exit\n");
    printf("==========================================\n");
    printf("Press a key: ");
}

void setMotorVelocity(std::vector<std::unique_ptr<dynamixel::Motor>>& motors, int32_t velocity) {
    printf("Setting velocity to %d for all motors...\n", velocity);
    for (auto& motor : motors) {
        auto result = motor->setGoalVelocity(static_cast<uint32_t>(velocity));
        if (result.isSuccess()) {
            printf("Motor ID %d: Velocity set successfully\n", motor->getID());
        } else {
            printf("Motor ID %d: Failed to set velocity\n", motor->getID());
        }
    }
}

void realTimeMonitoring(std::vector<std::unique_ptr<dynamixel::Motor>>& motors, int duration_seconds) {
    printf("\nReal-time monitoring for %d seconds (press Ctrl+C to stop early)...\n", duration_seconds);
    printf("Time | ");
    for (auto& motor : motors) {
        printf("ID%d(V/P)        | ", motor->getID());
    }
    printf("\n");
    printf("-----|");
    for (auto& motor : motors) {
        printf("-----------------|");
    }
    printf("\n");
    
    for (int i = 0; i < duration_seconds * 10; i++) { // 10Hz monitoring
        printf("%4.1fs| ", i * 0.1);
        
        for (auto& motor : motors) {
            auto vel_result = motor->getPresentVelocity();
            auto pos_result = motor->getPresentPosition();
            
            if (vel_result.isSuccess() && pos_result.isSuccess()) {
                printf("%6d/%6d | ", vel_result.value(), pos_result.value());
            } else {
                printf("  ERROR/ERROR  | ");
            }
        }
        printf("\n");
        
        usleep(100000); // 100ms delay
    }
    
    printf("Monitoring completed.\n");
}

int main() {
    printf("========== Dynamixel Velocity Control Test ==========\n");
    printf("Device: %s\n", DEVICENAME);
    printf("Baudrate: %d\n", BAUDRATE);
    printf("Motor IDs: %d, %d\n", DXL_ID1, DXL_ID2);
    printf("====================================================\n");

    try {
        dynamixel::Connector connector(DEVICENAME, 2.0f, BAUDRATE);
        auto motors = connector.findMotors(DXL_ID1, DXL_ID2);
        
        if (motors.empty()) {
            printf("No motors found! Please check connections.\n");
            return -1;
        }
        
        printf("Found %zu motor(s):\n", motors.size());
        for (const auto& motor : motors) {
            printf("- ID: %d, Model: %s (%d)\n", 
                   motor->getID(), 
                   motor->getModelName().c_str(), 
                   motor->getModelNumber());
        }
        
        // Set all motors to velocity control mode
        for (auto& motor : motors) {
            setVelocityMode(motor);
        }
        
        printf("\nAll motors are now in velocity control mode.\n");
        
        int choice;
        while (true) {
            // Show current status
            printf("\n--- Current Status ---\n");
            for (auto& motor : motors) {
                printVelocityInfo(motor);
            }
            
            printMenu();
            choice = getch();
            printf("%c\n", choice);
            
            switch (choice) {
                case '1':
                    setMotorVelocity(motors, 50);
                    break;
                case '2':
                    setMotorVelocity(motors, 100);
                    break;
                case '3':
                    setMotorVelocity(motors, 200);
                    break;
                case '4':
                    setMotorVelocity(motors, -50);
                    break;
                case '5':
                    setMotorVelocity(motors, -100);
                    break;
                case '6':
                    setMotorVelocity(motors, -200);
                    break;
                case '7':
                    setMotorVelocity(motors, 0);
                    break;
                case '8':
                    realTimeMonitoring(motors, 5);
                    break;
                case '9': {
                    printf("Enter custom velocity (-1000 to 1000): ");
                    int custom_vel;
                    scanf("%d", &custom_vel);
                    if (custom_vel >= -1000 && custom_vel <= 1000) {
                        setMotorVelocity(motors, custom_vel);
                    } else {
                        printf("Invalid velocity range!\n");
                    }
                    break;
                }
                case '0':
                    printf("Stopping all motors...\n");
                    setMotorVelocity(motors, 0);
                    usleep(500000); // Wait 0.5 seconds
                    
                    printf("Disabling torque...\n");
                    for (auto& motor : motors) {
                        motor->disableTorque();
                    }
                    printf("Exiting...\n");
                    return 0;
                default:
                    printf("Invalid choice!\n");
                    break;
            }
            
            usleep(100000); // Small delay after each command
        }
        
    } catch (const std::exception& e) {
        printf("Error: %s\n", e.what());
        return -1;
    }

    return 0;
}

