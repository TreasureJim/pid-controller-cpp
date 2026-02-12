#pragma once

#include <cstdint>

class PIDController {
public:
	PIDController(float Kp, float Ki, float Kd, uint16_t period_time);
	~PIDController() = default;

	void SetPeriodTime(uint16_t period);
	void SetCoefficients(float Kp, float Ki, float Kd);
	void SetLimits(float min, float max);
	void Clear();
	float Update(float goal, float current);

private:
	float kp, ki, kd, last_input, min, max;
	uint16_t period_time;
	float error_sum;
};
