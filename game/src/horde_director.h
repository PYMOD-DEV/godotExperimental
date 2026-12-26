#pragma once

#include <godot_cpp/classes/node3d.hpp>

// Decides when zombie waves start and how big they are.
// Spawning the zombies themselves comes later; for now it only counts and announces waves.
class HordeDirector : public godot::Node3D {
	GDCLASS(HordeDirector, godot::Node3D)

	int zombies_per_wave = 50;
	int current_wave = 0;

protected:
	// Tells Godot which methods, properties and signals the editor and scripts can use.
	static void _bind_methods();

public:
	void set_zombies_per_wave(int p_count);
	int get_zombies_per_wave() const;

	int get_current_wave() const;

	void start_next_wave();
};
