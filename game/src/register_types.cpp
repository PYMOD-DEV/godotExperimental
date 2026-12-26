#include "horde_director.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

static void initialize_zombie_rts(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
	// Every new C++ node needs a line here before Godot can see it.
	GDREGISTER_CLASS(HordeDirector);
}

static void uninitialize_zombie_rts(ModuleInitializationLevel p_level) {
}

// Godot calls this when it loads the library. The name must match entry_symbol in zombie_rts.gdextension.
extern "C" GDExtensionBool GDE_EXPORT zombie_rts_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
	GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

	init_obj.register_initializer(initialize_zombie_rts);
	init_obj.register_terminator(uninitialize_zombie_rts);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

	return init_obj.init();
}
