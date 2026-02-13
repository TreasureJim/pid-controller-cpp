#include "pid.hpp"
#include <algorithm>
#include <cmath>

PIDController::PIDController(float Kp, float Ki, float Kd, uint16_t period_time): period_time(period_time), min(-INFINITY), max(INFINITY) {
	this->SetCoefficients(Kp, Ki, Kd);
}

void PIDController::SetCoefficients(float Kp, float Ki, float Kd) {
	this->kp = Kp;
	// Include the time in the coefficients so it is a one time calculation instead of at every update
	this->ki = Ki / (float) this->period_time;
	this->kd = Kd / (float) this->period_time;
}

void PIDController::SetPeriodTime(uint16_t period) {
	if (period == 0) return;

	float ratio = (float) period / (float) this->period_time;
	this->ki *= ratio;
	this->kd /= ratio;

	this->period_time = period;
}

void PIDController::SetLimits(float min, float max) {
	if (std::isnan(min) || std::isnan(max) || min > max) return;
	this->min = min;
	this->max = max;

	this->error_sum = std::clamp(this->error_sum, this->min, this->max);
}

void PIDController::Clear() {
	this->last_input = 0;
	this->error_sum = 0;
}

float PIDController::Update(float goal, float input) {
	float error = goal - input;
	this->error_sum = std::clamp(this->error_sum + error, this->min, this->max);
	
	// Derivative is diff in input instead of diff in error to avoid derivative kick
	float output = this->kp * error + this->ki * this->error_sum - this->kd * (input - this->last_input);
	this->last_input = input;
	return std::clamp(output, this->min, this->max);
}
