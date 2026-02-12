#include "../pid.hpp"
#include <cmath>
#include <format>
#include <fstream>
#include <vector>

class Heater {
private:
  double temp;
  double ambient;
  double heating_rate;
  double cooling_rate;

public:
  // Constructor with default parameters
  Heater(double ambient_temp = 20.0, double heating_rate = 0.5,
         double cooling_rate = 0.1)
      : temp(ambient_temp), ambient(ambient_temp), heating_rate(heating_rate),
        cooling_rate(cooling_rate) {}

  // Update the heater temperature
  virtual double Update(double power, double dt = 0.1) {
    // power: 0-100% (or 0-1)
    // Simple physics: heating vs cooling to ambient
    double heating = power * heating_rate;
    double cooling = (temp - ambient) * cooling_rate;
    temp += (heating - cooling) * dt;
    return temp;
  }

  // Get current temperature
  double GetTemperature() const { return temp; }

  // Set ambient temperature
  void SetAmbient(double ambient_temp) { ambient = ambient_temp; }

  // Reset to initial conditions
  void Reset(double initial_temp = 20.0) { temp = initial_temp; }
};

class HeaterNonLinear : public Heater {
public:
  HeaterNonLinear(double ambient_temp = 20.0, double heating_rate = 0.3,
                  double cooling_rate = 0.05)
      : Heater(ambient_temp, heating_rate, cooling_rate) {}

  double Update(double power, double dt = 0.1) override {
    // Less efficient at low/high power - nonlinear response
    double effective_power = 0.5 * (1 - std::cos(power * M_PI / 100.0));
    return Heater::Update(effective_power * 100,
                          dt); // Scale back to 0-100
  }
};

void simulate_pid(std::ofstream &ofstream, PIDController &pid, Heater &heater) {
  for (int i = 0; i <= 2500; i++) {
    auto output = pid.Update(100, heater.GetTemperature());
    ofstream << std::format("{},", output);
    heater.Update(output);
  }
}

int main() {
  std::ofstream file;
  auto pid = PIDController(0.1, 0.2, 0.0, 100);

  {
    auto heater = Heater();
    file.open("heater.out");
    simulate_pid(file, pid, heater);
    file.close();
  }

  {
    pid.Clear();
    auto heater = HeaterNonLinear();
    file.open("heater_nonlinear.out");
    simulate_pid(file, pid, heater);
    file.close();
  }

  return 0;
}
