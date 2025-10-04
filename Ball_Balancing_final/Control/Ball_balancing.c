#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "usbd_cdc_if.h"
#include "Ball_balancing.h"
#include "main.h"

Axis_t ball_current_axis;
Axis_t target_axis;
char char_number[CHAR_BUFFER_SIZE];
char temp[20];
int recieve_data = 1;
Axis_t prev_target_axis;
Axis_t last_error;
Axis_t integ_vlaue;
Axis_t pid_out;
int now, pid_step = 0, last = 0;

extern TIM_HandleTypeDef htim2; // defined in main.c

float pid_control(float current_axis, float target_axis, float* last_error, float* integ)
{
	float error = target_axis - current_axis;
	*integ += Ki * error * dt;
	if (*integ > INTEG_MAX) *integ = INTEG_MAX;
	if (*integ < INTEG_MIN) *integ = INTEG_MIN;
	float deriv = Kd * (error - *last_error) / dt;
	float out = Kp * error + *integ + deriv;
	*last_error = error;
	pid_step++;

	return out;
}


void servo_driver(float pid_value, int which_motor)
{
	if(which_motor == 1) // the axis of the first motor
	{
	if(pid_value > 800) pid_value = 800;
	else if(pid_value < -800) pid_value = -800;
	int servo_position = 1350 - (int)pid_value;
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, servo_position);
	}

	else if(which_motor == 2) // the axis of the second motor
	{
		if(pid_value > 900) pid_value = 900;
		else if(pid_value < -1000) pid_value = -1000;
		int servo_position = 1400 + (int)pid_value;
		__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, servo_position);
	}
	else return;
}


void process_data(uint8_t* Buf, uint32_t Len)
{
	int j = 0;
	char temp[64];
	for (int i = 0; i < Len; i++)
	{
		if(Buf[i] == ',')
		{
			ball_current_axis.x = atof(char_number);
			memset(char_number, 0, CHAR_BUFFER_SIZE);
			j = 0;
		}
		else if(Buf[i] == '\n')
		{
			ball_current_axis.y = atof(char_number);
			memset(char_number, 0, CHAR_BUFFER_SIZE);
			j = 0;
			break;
		}
		else
		{
			char_number[j++] = Buf[i];
			continue;
		}
	}
		sprintf(temp, "%d,%d\n", (int)ball_current_axis.x, (int)ball_current_axis.y);
		CDC_Transmit_FS((uint8_t*)temp, strlen(temp));
}

void get_new_coordinates(uint8_t* Buf, uint32_t Len)
{
	int j = 0;
	for (int i = 1; i < Len; i++)
	{
		if(Buf[i] == ',')
		{
			target_axis.x = atof(char_number);
			memset(char_number, 0, CHAR_BUFFER_SIZE);
			j = 0;
		}
		else if(Buf[i] == '\n')
		{
			target_axis.y = atof(char_number);
			memset(char_number, 0, CHAR_BUFFER_SIZE);
			j = 0;
			break;
		}
		else
		{
			char_number[j++] = Buf[i];
			continue;
		}
	}
}

void init_all()
{
	HAL_TIM_PWM_Start (&htim2, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start (&htim2, TIM_CHANNEL_2);
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 1350);
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 1400);
	target_axis.x = 150;
	target_axis.y = 150;
	prev_target_axis.x = 150;
	prev_target_axis.y = 150;
}

void main_app()
{
	now = HAL_GetTick();
	if(now - last >= 17)
	{
		if(recieve_data == 0)
		{
			if (pid_step >= 40)
			{
				if(target_axis.x - prev_target_axis.x > 15) prev_target_axis.x += 15;
				else if(target_axis.x - prev_target_axis.x < -15) prev_target_axis.x -= 15;
				else prev_target_axis.x = target_axis.x;
				if(target_axis.y - prev_target_axis.y > 15) prev_target_axis.y += 15;
				else if(target_axis.y - prev_target_axis.y < -15) prev_target_axis.y -= 15;
				else prev_target_axis.y = target_axis.y;
				pid_step = 0;
			}

			pid_out.x = pid_control(ball_current_axis.x, prev_target_axis.x, &last_error.x, &integ_vlaue.x);
			pid_out.y = pid_control(ball_current_axis.y, prev_target_axis.y, &last_error.y, &integ_vlaue.y);
			servo_driver(pid_out.x, 1);
			servo_driver(pid_out.y, 2);
			recieve_data = 1; // recieve the next data
			last = now;
		}
	}
}
