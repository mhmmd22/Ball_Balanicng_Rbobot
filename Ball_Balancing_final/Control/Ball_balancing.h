/*
 * control.h
 *
 *  Created on: Sep 12, 2025
 *      Author: muham
 */

#ifndef BALL_BALANCING_H_
#define BALL_BALANCING_H_

#include <stdio.h>
#include <main.h>

#define INTEG_MAX 500.0f
#define INTEG_MIN -500.0f
#define dt 0.017f
static const float Kd = 0.145;
static const float Ki = 0.1;
static const float Kp = 0.95;
#define CHAR_BUFFER_SIZE 32

typedef struct {
    float x;
    float y;
} Axis_t;


float pid_control(float current_axis, float target_axis, float* last_error, float* integ); // pid control algorithm
void process_data(uint8_t* Buf, uint32_t Len);
void servo_driver(float pid_value, int which_motor);
void get_new_coordinates(uint8_t* Buf, uint32_t Len);
void init_all();
void main_app();

#endif /* CONTROL_CONTROL_H_ */
