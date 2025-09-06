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



int main() {

    printf("Dynamixel API Test\n");
    dynamixel::Connector connector(DEVICENAME, 2.0f, BAUDRATE);

    auto motor = connector.findMotors(DXL_ID1, DXL_ID2);

    // printf
    for (const auto& m : motor) {
        printf("Motor ID: %d\n", m->getID());
        printf("Model Number: %d\n", m->getModelNumber());
    }


    return 0;
}

