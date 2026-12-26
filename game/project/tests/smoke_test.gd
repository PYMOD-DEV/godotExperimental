extends SceneTree
# Checks that the C++ library loads and HordeDirector works in the main scene.
# Run from game/: <godot> --headless --path project --script res://tests/smoke_test.gd

var failures := 0


func _initialize() -> void:
	check(ClassDB.class_exists("HordeDirector"), "HordeDirector is registered")
	if failures == 0:
		var main: Node = load("res://scenes/main.tscn").instantiate()
		var director: Node = main.get_node("HordeDirector")
		check(director.get_class() == "HordeDirector", "main scene uses the C++ node")

		var waves := []
		director.connect("wave_started", func(wave: int, count: int) -> void: waves.append([wave, count]))
		director.set("zombies_per_wave", 120)
		director.call("start_next_wave")
		director.call("start_next_wave")
		check(waves == [[1, 120], [2, 120]], "waves are announced in order with their size")
		check(director.call("get_current_wave") == 2, "current wave is tracked")
		main.free()
	quit(1 if failures else 0)


func check(passed: bool, description: String) -> void:
	print(("PASS: " if passed else "FAIL: ") + description)
	if not passed:
		failures += 1
