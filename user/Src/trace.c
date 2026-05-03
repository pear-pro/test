#include "Includes.h"
#include "motor.h"
#include "trace.h"
#include "encoder.h"

// void trace(void) {
//     if (D1==0&&D2==0&&D3==0&&D4==0) {
//         motor_speed_set(0, 0);
//         return;
//     }
//         if (D1==1&&D2==0&&D3==0&&D4==1)motor_speed_set(30, 30);
//         else if (D1==1&&D2==1&&D3==0&&D4==1) motor_speed_set(32, 28);
//         else if (D1==1&&D2==1&&D3==0&&D4==0) motor_speed_set(35, 25);
//         else if (D1==1&&D2==1&&D3==1&&D4==0) motor_speed_set(40, 20);
//         else if (D1==1&&D2==0&&D3==1&&D4==1) motor_speed_set(28, 32);
//         else if (D1==0&&D2==0&&D3==1&&D4==1) motor_speed_set(25, 35);
//         else if (D1==0&&D2==1&&D3==1&&D4==1) motor_speed_set(20, 40);
//         else if (D1==1&&D2==1&&D3==1&&D4==1) {
//             motor_speed_set(0, 0);
//         }
// }