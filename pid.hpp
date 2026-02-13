#pragma once

#include <cstdint>

class PIDController {
public:
	PIDController(float Kp, float Ki, float Kd, uint16_t period_time);
	~PIDController() = default;

	void SetPeriodTime(uint16_t period);
	void SetCoefficients(float Kp, float Ki, float Kd);
	void SetLimits(float min, float max);
	// Clear integrator and last error/input
	void Clear();
	// Calculate next PID step using given setpoint and current value
	// Returns: calculated output for PID step
	float Update(float goal, float current);

private:
	uint16_t period_time;
	float kp, ki, kd, last_input, min, max;
	float error_sum;
};
