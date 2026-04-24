#include <iostream>
using namespace std;

enum EngineType { GAS,
                  ELECTRIC,
                  HYBRID };

class GasolineEngine {
  int speed = 0;

 public:
  void start() { cout << "Gasoline Engine Started" << endl; }
  void stop() { cout << "Gasoline Engine Stopped" << endl; }
  void setSpeed(int s) {
    speed = s;
    cout << "Gasoline Engine Speed: " << s << endl;
  }
};

class ElectronicEngine {
  int speed = 0;

 public:
  void start() { cout << "Electronic Engine Started" << endl; }
  void stop() { cout << "Electronic Engine Stopped" << endl; }
  void setSpeed(int s) {
    speed = s;
    cout << "Electronic Engine Speed: " << s << endl;
  }
};

class MixedHybridEngine {
  GasolineEngine gasEngine;
  ElectronicEngine electricEngine;
  bool usingGas = false;
  int speed = 0;

 public:
  void start() {
    usingGas = false;
    electricEngine.start();
  }
  void stop() {
    if (usingGas)
      gasEngine.stop();
    else
      electricEngine.stop();
  }
  void setSpeed(int newSpeed) {
    if (newSpeed >= 50 && speed < 50) {
      gasEngine.start();
      electricEngine.stop();
      usingGas = true;
    } else if (newSpeed < 50 && speed >= 50) {
      electricEngine.start();
      gasEngine.stop();
      usingGas = false;
    }
    speed = newSpeed;
    if (usingGas)
      gasEngine.setSpeed(speed);
    else
      electricEngine.setSpeed(speed);
  }
};

class Car {
  GasolineEngine gasEngine;
  ElectronicEngine electronicEngine;
  MixedHybridEngine hybridEngine;
  EngineType type;
  int speed = 0;

 public:
  void setEngine(EngineType t) { type = t; }

  void start() {
    speed = 0;
    if (type == GAS)
      gasEngine.start();
    else if (type == ELECTRIC)
      electronicEngine.start();
    else
      hybridEngine.start();
  }

  void stop() {
    if (type == GAS)
      gasEngine.stop();
    else if (type == ELECTRIC)
      electronicEngine.stop();
    else
      hybridEngine.stop();
    speed = 0;
  }

  void accelerate() {
    if (speed < 200) speed += 20;
    if (type == GAS)
      gasEngine.setSpeed(speed);
    else if (type == ELECTRIC)
      electronicEngine.setSpeed(speed);
    else
      hybridEngine.setSpeed(speed);
  }

  void brake() {
    if (speed > 0) speed -= 20;
    if (type == GAS)
      gasEngine.setSpeed(speed);
    else if (type == ELECTRIC)
      electronicEngine.setSpeed(speed);
    else
      hybridEngine.setSpeed(speed);
  }
};

class CarFactory {
 public:
  static Car createCar(EngineType type) {
    Car car;
    car.setEngine(type);
    return car;
  }
  static void installEngine(Car& car, EngineType type) {
    car.setEngine(type);
  }
};

int main() {
  cout << "Gasoline Car" << endl;
  Car car1 = CarFactory::createCar(GAS);
  car1.start();
  car1.accelerate();
  car1.accelerate();
  car1.brake();
  car1.brake();
  car1.stop();

  cout << endl
       << "Hybrid Car" << endl;
  Car car2 = CarFactory::createCar(HYBRID);
  car2.start();
  car2.accelerate();
  car2.accelerate();
  car2.accelerate();
  car2.brake();
  car2.brake();
  car2.brake();
  car2.stop();

  cout << endl
       << "Replace Engine" << endl;
  CarFactory::installEngine(car1, HYBRID);
  car1.start();
  car1.accelerate();
  car1.accelerate();
  car1.accelerate();
  car1.brake();
  car1.brake();
  car1.brake();
  car1.stop();

  return 0;
}