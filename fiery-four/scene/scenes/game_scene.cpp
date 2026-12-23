#include "game_scene.h"
#include "pause_menu_scene.h"
#include "../../common/Random.h"
#include "../../roomgen/room_generator.h"

GameScene::GameScene(SceneManager& p_scene_manager)
	: scene_manager(p_scene_manager),
	  seed(Random::generateWorldSeed()),
	  map_generator(seed),
		  player(EntityConfig(
			  100,
			  100.0f,
			  1.0f,
			  25,
			  24,
			  AnimConfig("assets/sprites/knight/Knight_Idle.png","assets/sprites/knight/Knight_Walk.png",
				  "assets/sprites/knight/Knight_Attack01.png",
				  0.65f,
				  0.9f,
				  0.35f
			  )
		  )){

	font = Ref<Font>(memnew(Font));
	font->load_default(32.0f);

	room_renderer.load_tileset("assets/tileset/tileset.png");

	Room start{};

	start.right = 1;
	start.left = 1;
	start.up = 1;
	start.down = 1;

	start.enemy_count = 0; // no spawnkill pls

	map.insert(current_coords, start);

	enter_room(current_coords);
}

// Very basic movement.
// TODO actual movement. majd ha lesz player
void GameScene::input_event(const Ref<InputEvent> &p_event) {
	Ref<InputEventKey> key = p_event;

	if (!key.is_valid() || !key->is_pressed() || key->is_echo())
		return;

	switch (key->get_scancode()) {
		case KEY_P:
		case KEY_ESCAPE:
			scene_manager.pause_game(
					Ref<Scene>(memnew(PauseMenuScene(scene_manager))));
			break;

		case KEY_RIGHT:
			move_to(RIGHT);
			break;

		case KEY_LEFT:
			move_to(LEFT);
			break;

		case KEY_UP:
			move_to(UP);
			break;

		case KEY_DOWN:
			move_to(DOWN);
			break;
		default:;
	}
}

void GameScene::update(float p_delta) {
	elapsed_seconds += AppWindow::get_singleton()->get_delta();
	player.update(p_delta);
	for (int i = 0; i < enemies.size(); i++) {
		enemies[i]->update(p_delta);
	}
}

void GameScene::render() {
	Renderer *renderer = Renderer::get_singleton();
	renderer->clear_screen(Color(0.08f, 0.08f, 0.12f));

	const Vector2i win_size = renderer->get_window_size();
	if (win_size.x <= 0 || win_size.y <= 0)
		return;

	const float tile_scale = calculate_room_scale(win_size.x, win_size.y);
	const float room_pixel_width = ROOM_PIXEL_WIDTH * tile_scale;
	const float room_pixel_height = ROOM_PIXEL_HEIGHT * tile_scale;

	renderer->camera_2d_reset();
	renderer->camera_2d_projection_set_to_window();
	renderer->set_depth_buffer_enable(false);
	renderer->set_face_culling(Renderer::FACE_CULLING_OFF);

	const Vector2 room_offset(
		Math::floor((win_size.x - room_pixel_width) * 0.5f),
		Math::floor((win_size.y - room_pixel_height) * 0.5f)
	);

	room_renderer.render(renderer, current_layout, room_offset, tile_scale);

	player.render(renderer, room_offset,tile_scale);

	if (map.empty())
		return;

	const Color connection_color(0.65f, 0.65f, 0.65f);
	const Color visited_color(0.40f, 0.40f, 0.45f);
	const Color unvisited_color(0.15f, 0.15f, 0.20f);
	const Color current_color(0.15f, 0.55f, 0.30f);
	const Color start_color(0.85f, 0.65f, 0.15f);
	const Color border_color(0.75f, 0.75f, 0.75f);

	constexpr short minimap_radius = 2;
	const float spacing = win_size.x >= 800 ? 42.0f : 36.0f;
	const float room_size = spacing * 0.60f;
	const float border_width = room_size * 0.08f;
	const float line_width = spacing >= 40.0f ? 4.0f : 3.0f;
	const float margin = 12.0f;

	const float grid_right = win_size.x - margin - room_size * 0.5f;
	const float origin_x = grid_right - minimap_radius * spacing;
	const float origin_y = margin + room_size * 0.5f + minimap_radius * spacing;

	// Draw connections first so room nodes are never painted over them.
	for (auto *entry = map.front(); entry; entry = entry->next) {
		const Coords &pos = entry->key();
		const Room &room = entry->value();

		const int dx = static_cast<int>(pos.x) - static_cast<int>(current_coords.x);
		const int dy = static_cast<int>(pos.y) - static_cast<int>(current_coords.y);

		if (dx < -minimap_radius || dx > minimap_radius ||
				dy < -minimap_radius || dy > minimap_radius)
			continue;

		const float cx = origin_x + dx * spacing;
		const float cy = origin_y - dy * spacing;

		const Room *right =
				map.getptr(pos + Coords{ 1, 0 });
		if (room.right && right && right->left &&
				dx + 1 <= minimap_radius && dy >= -minimap_radius &&
				dy <= minimap_radius) {
			renderer->draw_rect(
					Rect2(
							cx + room_size * 0.5f,
							cy - line_width * 0.5f,
							spacing - room_size,
							line_width),
					connection_color);
		}

		const Room *up =
				map.getptr(pos + Coords{ 0, 1 });
		if (room.up && up && up->down &&
				dx >= -minimap_radius && dx <= minimap_radius &&
				dy + 1 <= minimap_radius) {
			renderer->draw_rect(
					Rect2(
							cx - line_width * 0.5f,
							cy - spacing + room_size * 0.5f,
							line_width,
							spacing - room_size),
					connection_color);
		}
	}

	for (auto *entry = map.front(); entry; entry = entry->next) {
		const Coords &pos = entry->key();
		const Room &room = entry->value();

		const int dx = static_cast<int>(pos.x) - static_cast<int>(current_coords.x);
		const int dy = static_cast<int>(pos.y) - static_cast<int>(current_coords.y);

		if (dx < -minimap_radius || dx > minimap_radius ||
				dy < -minimap_radius || dy > minimap_radius)
			continue;

		const float cx = origin_x + dx * spacing;
		const float cy = origin_y - dy * spacing;

		Color color = room.visited ? visited_color : unvisited_color;
		if (pos == Coords{ 0, 0 })
			color = start_color;
		if (pos == current_coords)
			color = current_color;

		const float x = cx - room_size * 0.5f;
		const float y = cy - room_size * 0.5f;

		renderer->draw_rect(
				Rect2(x, y, room_size, room_size),
				border_color);
		renderer->draw_rect(
				Rect2(
						x + border_width,
						y + border_width,
						room_size - 2.0f * border_width,
						room_size - 2.0f * border_width),
				color);
	}


	for (int i = 0; i < enemies.size(); i++) {
		enemies[i]->render(renderer, room_offset, tile_scale);
	}
}

void GameScene::enter_room(Coords coords) {
	if (!map.has(coords))
		return;

	current_coords = coords;

	Room *room = map.getptr(current_coords);
	if (!room->visited) {
		map_generator.generateNeighbours(map, coords);
		room = map.getptr(current_coords); // Újra lekérjük az insert-ek után!
		room->visited = 1;
	}

	current_layout = RoomGenerator::generate(seed, current_coords, *room);

	player.set_room_layout(current_layout);

	player.set_position(Vector2(
	ROOM_PIXEL_WIDTH / 2.0f - 50.0f,
	ROOM_PIXEL_HEIGHT / 2.0f - 50.0f
	));


	clear_enemies();

	AnimConfig enemy_anim(
		"assets/sprites/blood_monster/Blood Monster_A_Idle.png",
		"assets/sprites/blood_monster/Blood Monster_A_Walk.png",
		"assets/sprites/blood_monster/Blood Monster_A_Attack01.png",
		0.65f,
		0.9f,
		0.35f
	);

	EntityConfig enemy_config(
		50, 60.0f, 1.0f, 10,24, enemy_anim
	);

	for (int i = 0; i < room->enemy_count; i++) {
		Enemy* enemy = memnew(Enemy(enemy_config));
		enemy->set_room_layout(current_layout);
		enemy->set_target(player);
		enemy->set_position(
			player.get_position() + Vector2(30.0f * (i + 1), 30.0f)
		);

		enemies.push_back(enemy);
	}
}

bool GameScene::move_to(Direction dir) {
	const Room *room = map.getptr(current_coords);

	if (!room || !room->hasDoor(dir))
		return false;

	Coords next = current_coords;

	switch (dir) {
		case RIGHT:
			++next.x;
			break;
		case LEFT:
			--next.x;
			break;
		case UP:
			++next.y;
			break;
		case DOWN:
			--next.y;
			break;
		default:
			return false;
	}

	const Room *neighbour = map.getptr(next);

	if (!neighbour)
		return false;

	// Check the opposite door as well.
	if (!neighbour->hasDoor(static_cast<Direction>(dir ^ 1)))
		return false;

	enter_room(next);

	return true;
}

void GameScene::clear_enemies() {
	for (int i = 0; i < enemies.size(); i++) {
		memdelete(enemies[i]);
	}

	enemies.clear();
}
