#include <iostream>
#include "tank.cpp"

class Bullet {
	int size;
	int speed;
	int damage;
	std::unique_ptr<Tank> tank_that_fired;

};