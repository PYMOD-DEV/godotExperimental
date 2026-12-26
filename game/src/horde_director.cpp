#include "horde_director.h"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void HordeDirector::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_zombies_per_wave", "count"), &HordeDirector::set_zombies_per_wave);
	ClassDB::bind_method(D_METHOD("get_zombies_per_wave"), &HordeDirector::get_zombies_per_wave);
	ClassDB::bind_method(D_METHOD("get_current_wave"), &HordeDirector::get_current_wave);
	ClassDB::bind_method(D_METHOD("start_next_wave"), &HordeDirector::start_next_wave);

	ADD_PROPERTY(PropertyInfo(Variant::INT, "zombies_per_wave", PROPERTY_HINT_RANGE, "1,10000,1"), "set_zombies_per_wave", "get_zombies_per_wave");

	ADD_SIGNAL(MethodInfo("wave_started", PropertyInfo(Variant::INT, "wave"), PropertyInfo(Variant::INT, "zombie_count")));
}

void HordeDirector::set_zombies_per_wave(int p_count) {
	ERR_FAIL_COND_MSG(p_count < 1, "A wave needs at least one zombie.");
	zombies_per_wave = p_count;
}

int HordeDirector::get_zombies_per_wave() const {
	return zombies_per_wave;
}

int HordeDirector::get_current_wave() const {
	return current_wave;
}

void HordeDirector::start_next_wave() {
	current_wave++;
	emit_signal("wave_started", current_wave, zombies_per_wave);
}
