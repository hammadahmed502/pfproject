#include <iostream>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

using namespace sf;
using namespace std;

int screen_x = 1136;
int screen_y = 896;

const int TILE = 28;
const int MAX_PIECES = 25;
// Reserve bottom HUD area for the scoreboard black rectangle
const float HUD_HEIGHT = 112.0f;

void display_background(RenderWindow&, Sprite&, RectangleShape&);
void draw_level(RenderWindow&, Sprite&, Texture&, Texture[], int, Texture&,
                float[][MAX_PIECES][5], int[], int);
void play_hit_sound(Sound&);
bool check_solid_collision(float[][MAX_PIECES][5], int[], int, float, float, float, float);
float find_floor(float[][MAX_PIECES][5], int[], int, float, float, float, float);
float find_ceiling(float[][MAX_PIECES][5], int[], int, float, float, float, float);
bool find_ladder(float[][MAX_PIECES][5], int[], int, float, float&, float&, float&);
float spawn_right_of_quinn_x(float, int, int, int, int, int&);

void player_kneel(float&, int&, const int, const int, bool&, bool, float, int, int, bool, float[][MAX_PIECES][5], int[]);
void player_movement(float&, float&, const int, float&, bool&, bool, bool&, bool&, bool&, bool&, Sound&, const float, const float, const int, int&, const int, bool&, float[][MAX_PIECES][5], int[]);
void player_gravity(float&, float&, bool&, Sound&, const float, const float, const int, float, int, int, bool&, float[][MAX_PIECES][5], int[]);
void update_player_whip(bool&, bool&, int&, int&, const int, Sound&);
void update_player_sprite(Sprite&, Texture&, Texture&, Texture&, Texture&, bool, bool, bool, bool, int, int&, int&, const int, int&, int&, int&);
void update_whip_hitbox(bool, bool, bool, bool, int, float, float, int, int, bool&, float&, float&, float&, float&);
void check_whip_hits(bool, float, float, float, float, int,
                     float[], float[], int[], bool[], bool[], const int, int, int,
                     float[], float[], int[], bool[], bool[], const int, int, int,
                     float[], float[], int[], bool[], bool[], const int, int, int,
                     float[], float[], float[], int[], int[], int[], bool[], int&, const int,
                     Sound&);

void init_crawlers(bool[], bool[], const int);
void spawn_next_crawler(int&, int&, float, int, float[], float[], float[], float[], int[], bool[], bool[], bool[], bool[], const int, const int, const int, const int, const int);
void update_crawlers(float[], float[], float[], float[], int[], bool[], bool[], bool[], bool[], const int, const int, const int, const float, const float, const int, const int, float[][MAX_PIECES][5], int[]);
void display_crawlers(RenderWindow&, Sprite&, Texture&, float[], float[], int[], bool[], bool[], bool[], const int, const int, const int, const float);

void init_blue_enemies(bool[], bool[], const int);
void spawn_next_blue_enemy(int&, int&, float, int, float[], float[], float[], float[], int[], int[], bool[], bool[], bool[], bool[], const int, const int, const int, const int, const int);
void update_blue_enemies(float, float[], float[], float[], float[], int[], int[], bool[], bool[], bool[], bool[], const int, const int, const int, const float, const float, const int, const int, float[][MAX_PIECES][5], int[]);
void display_blue_enemies(RenderWindow&, Sprite&, Texture&, Texture&, float[], float[], int[], bool[], bool[], bool[], bool[], const int, const int, const int, const float);

void init_flying_insects(bool[], bool[], const int);
void spawn_next_flying_insect(int&, int&, float, int, float[], float[], float[], float[], float[], int[], bool[], bool[], bool[], const int, const int, const int, const int, const int, const int);
void update_flying_insects(float[], float[], float[], float[], float[], int[], bool[], bool[], bool[], const int, const int, const int, const int, const int, const int);
void display_flying_insects(RenderWindow&, Sprite&, Texture&, float[], float[], int[], bool[], bool[], bool[], const int, const int, const int, const float);

void init_coins(bool[], int[], int[], int[], const int);
void spawn_coin(float[], float[], float[], int[], int[], int[], bool[], int&, const int, float, float);
void update_coins(float[], float[], float[], int[], int[], int[], bool[], const int, const float, const int, const float, float, float, int, int, int&, Sound&, float[][MAX_PIECES][5], int[]);
void display_coins(RenderWindow&, Sprite&, Texture&, float[], float[], int[], bool[], const int, const int, const int, const float);

int main() {
    srand((unsigned int)time(0));

    RenderWindow window(VideoMode(screen_x, screen_y), "VICE: Project Doom - Stage 2-1", Style::Resize);
    window.setFramerateLimit(60);

    // ===================== FOUR-SCREEN STAGE 2-1 MAP =====================
    // Piece types:
    // 1 = continuous bottom floor made from Data/block1.png
    // 4 = raised solid block platform made from Data/block1.png
    // 6 = climbable ladder made from Data/lv_ladder.png
    // Format: { type, x_tiles, y_tiles, width_tiles, height_tiles }
    // Ground top is y=24*TILE (672px). The infographic/HUD area begins at y=784px.
    // Each screen has strictly 2 block layers above the floor, an open centre,
    // and no top-right blocks.
    int piece_count[4] = { 5, 6, 5, 6 };
    float level_data[4][MAX_PIECES][5] = {
        {   // SCREEN 1: 2 Block Layers Above Floor (y=18.2 & y=12.8), No Top-Right Blocks
            { 1,  0.0f, 24.0f, 40.55f, 1.45f },
            { 4,  2.5f, 18.2f,  6.5f,  1.45f },
            { 4, 24.8f, 18.2f, 14.2f,  1.45f },
            { 4,  5.6f, 12.8f,  7.0f,  1.45f },
            { 6, 23.35f, 18.2f, 1.45f,  5.8f }
        },
        {   // SCREEN 2: 2 Block Layers Above Floor (y=18.0 & y=12.4), No Top-Right Blocks
            { 1,  0.0f, 24.0f, 40.55f, 1.45f },
            { 4,  2.4f, 18.0f,  7.2f,  1.45f },
            { 4, 24.5f, 18.0f, 14.5f,  1.45f },
            { 4,  5.0f, 12.4f,  7.6f,  1.45f },
            { 6,  3.55f, 12.4f, 1.45f, 11.6f },
            { 6, 23.05f, 18.0f, 1.45f,  6.0f }
        },
        {   // SCREEN 3: 2 Block Layers Above Floor (y=18.4 & y=13.0), No Top-Right Blocks
            { 1,  0.0f, 24.0f, 40.55f, 1.45f },
            { 4,  2.4f, 18.4f,  6.2f,  1.45f },
            { 4, 25.0f, 18.4f, 14.0f,  1.45f },
            { 4,  6.4f, 13.0f,  6.8f,  1.45f },
            { 6, 23.55f, 18.4f, 1.45f,  5.6f }
        },
        {   // SCREEN 4: 2 Block Layers Above Floor (y=18.0 & y=12.6), No Top-Right Blocks
            { 1,  0.0f, 24.0f, 40.55f, 1.45f },
            { 4,  2.5f, 18.0f,  6.8f,  1.45f },
            { 4, 24.8f, 18.0f, 14.2f,  1.45f },
            { 4,  5.5f, 12.6f,  7.5f,  1.45f },
            { 6,  4.05f, 12.6f, 1.45f, 11.4f },
            { 6, 23.35f, 18.0f, 1.45f,  6.0f }
        }
    };

    const float playfield_bottom = (float)screen_y - HUD_HEIGHT; // 784.0f
    const int ground_y = (int)(24 * TILE); // 672px (direct ground coordinates)
    const float respawn_x = 90.0f;

    // Black scoreboard bar at the bottom of the screen
    RectangleShape hud_bar(Vector2f((float)screen_x, HUD_HEIGHT));
    hud_bar.setPosition(0.0f, playfield_bottom);
    hud_bar.setFillColor(Color::Black);

    Texture bg_texture;
    bg_texture.loadFromFile("Data/bg.png");
    Sprite bg_sprite(bg_texture);
    Vector2u bg_size = bg_texture.getSize();
    if (bg_size.x > 0 && bg_size.y > 0) {
        const float bg_scale = max((float)screen_x / (float)bg_size.x,
                                   playfield_bottom / (float)bg_size.y);
        bg_sprite.setScale(bg_scale, bg_scale);
        bg_sprite.setPosition(((float)screen_x - bg_size.x * bg_scale) * 0.5f,
                              (playfield_bottom - bg_size.y * bg_scale) * 0.5f);
    }

    Texture block_texture;
    Texture ladder_texture;

    block_texture.loadFromFile("Data/block1.png");
    ladder_texture.loadFromFile("Data/lv_ladder.png");

    const int pillar_texture_count = 15;
    Texture pillar_textures[pillar_texture_count];
    const char* pillar_files[pillar_texture_count] = {
        "Data/1_green.png", "Data/1_lightblue.png", "Data/1_orange.png",
        "Data/1_purple.png", "Data/1_red.png",
        "Data/2_green.png", "Data/2_lightblue.png", "Data/2_orange.png",
        "Data/2_purple.png", "Data/2_red.png",
        "Data/3_Green.png", "Data/3_lightblue.png", "Data/3_orange.png",
        "Data/3_purple.png", "Data/3_red.png"
    };
    for (int i = 0; i < pillar_texture_count; ++i) {
        pillar_textures[i].loadFromFile(pillar_files[i]);
    }

    ladder_texture.setRepeated(true);

    Sprite level_sprite;

    Music level_music;
    level_music.openFromFile("Data/mus.ogg");
    level_music.setVolume(20);
    level_music.setLoop(true);
    level_music.play();

    SoundBuffer hit_buffer;
    hit_buffer.loadFromFile("Data/hit.wav");
    Sound hit_sound(hit_buffer);
    hit_sound.setVolume(50);

    SoundBuffer whip_buffer;
    whip_buffer.loadFromFile("Data/whip.wav");
    Sound whip_sound(whip_buffer);
    whip_sound.setVolume(50);

    SoundBuffer coin_buffer;
    coin_buffer.loadFromFile("Data/collect.wav");
    Sound coin_sound(coin_buffer);
    coin_sound.setVolume(60);

    // Player (Quinn) setup
    const int stand_height = 96;
    const int kneel_height = 68;
    const int player_width = 48;
    int player_height = stand_height;
    int score = 0;
    int current_screen = 1;
    const int max_screens = 4;
    bool is_on_ladder = false;

    float player_x = 90.0f;
    float player_y = (float)(ground_y - stand_height);
    float velocity_y = 0.0f;

    const float gravity = 0.9f;
    const float walk_speed = 6.0f;
    const float jump_velocity = -18.0f;
    const float terminal_velocity = 20.0f;

    bool on_ground = true;
    bool is_kneeling = false;
    bool facing_right = true;
    bool is_moving = false;
    bool was_against_wall = false;
    bool jump_key_released = true;

    bool is_whipping = false;
    bool was_q_pressed = false;
    int whip_frame = 0;
    int whip_timer = 0;
    const int whip_delay = 3;

    bool whip_hitbox_active = false;
    float whip_box_x = 0.0f;
    float whip_box_y = 0.0f;
    float whip_box_w = 0.0f;
    float whip_box_h = 0.0f;

    Texture run_texture, stand_whip_texture, run_whip_texture, crouch_whip_texture;
    run_texture.loadFromFile("Data/run.png");
    stand_whip_texture.loadFromFile("Data/stand_whip.png");
    run_whip_texture.loadFromFile("Data/run_whip.png");
    crouch_whip_texture.loadFromFile("Data/crouch_whip.png");

    int run_step = 0;
    int anim_timer = 0;
    const int anim_delay = 5;
    int frame_width = 18;
    int frame_height = 42;
    int foot_height = 42;

    const float player_scale = 2.65f;
    Sprite player_sprite(run_texture);
    player_sprite.setTextureRect(IntRect(1, 0, frame_width, frame_height));
    player_sprite.setScale(player_scale, player_scale);

    // Initial delay before enemies start spawning sequentially across the stage
    const int initial_enemy_delay = 300; // 5 seconds at 60 FPS
    int elapsed_frames = 0;

    // 1. Spiked Crawler setup (exactly 4 across the stage iteration)
    Texture crawler_texture;
    crawler_texture.loadFromFile("Data/spiked_crawler.png");
    int raw_crawler_width = (int)crawler_texture.getSize().x;
    int raw_crawler_height = (int)crawler_texture.getSize().y;
    if (raw_crawler_width <= 0) raw_crawler_width = 26;
    if (raw_crawler_height <= 0) raw_crawler_height = 24;

    const float crawler_scale = ((float)stand_height / (float)raw_crawler_height) * 0.78f;
    const int crawler_width = (int)(raw_crawler_width * crawler_scale + 0.5f);
    const int crawler_height = (int)(raw_crawler_height * crawler_scale + 0.5f);
    Sprite crawler_sprite(crawler_texture);

    const int max_crawlers = 4;
    float crawler_x[max_crawlers], crawler_y[max_crawlers], crawler_vx[max_crawlers], crawler_vy[max_crawlers];
    int crawler_screen[max_crawlers];
    bool crawler_alive[max_crawlers], crawler_gone[max_crawlers], crawler_facing_right[max_crawlers], crawler_on_ground[max_crawlers];
    int crawler_spawned_count = 0;
    int crawler_spawn_timer = 0;
    init_crawlers(crawler_alive, crawler_gone, max_crawlers);

    // 2. Blue Jumping Enemy setup (exactly 5 across the stage iteration)
    Texture blue_stand_texture, blue_jump_texture;
    blue_stand_texture.loadFromFile("Data/blue_jumping_enemy_1.png");
    blue_jump_texture.loadFromFile("Data/blue_jumping_enemy_2.png");
    int raw_blue_width = (int)blue_stand_texture.getSize().x;
    int raw_blue_height = (int)blue_stand_texture.getSize().y;
    if (raw_blue_width <= 0) raw_blue_width = 18;
    if (raw_blue_height <= 0) raw_blue_height = 32;

    const float blue_scale = ((float)stand_height / (float)raw_blue_height) * 0.92f;
    const int blue_width = (int)(raw_blue_width * blue_scale + 0.5f);
    const int blue_height = (int)(raw_blue_height * blue_scale + 0.5f);
    Sprite blue_sprite(blue_stand_texture);

    const int max_blue_enemies = 5;
    float blue_x[max_blue_enemies], blue_y[max_blue_enemies], blue_vx[max_blue_enemies], blue_vy[max_blue_enemies];
    int blue_jump_timer[max_blue_enemies], blue_screen[max_blue_enemies];
    bool blue_alive[max_blue_enemies], blue_gone[max_blue_enemies], blue_facing_right[max_blue_enemies], blue_on_ground[max_blue_enemies];
    int blue_spawned_count = 0;
    int blue_spawn_timer = 35;
    init_blue_enemies(blue_alive, blue_gone, max_blue_enemies);

    // 3. Flying Insect setup (exactly 6 across the stage iteration)
    Texture insect_texture;
    insect_texture.loadFromFile("Data/flying_insect.png");
    int raw_insect_width = (int)insect_texture.getSize().x;
    int raw_insect_height = (int)insect_texture.getSize().y;
    if (raw_insect_width <= 0) raw_insect_width = 24;
    if (raw_insect_height <= 0) raw_insect_height = 18;

    const float insect_scale = ((float)stand_height / (float)raw_insect_height) * 0.52f;
    const int insect_width = (int)(raw_insect_width * insect_scale + 0.5f);
    const int insect_height = (int)(raw_insect_height * insect_scale + 0.5f);
    Sprite insect_sprite(insect_texture);

    const int max_insects = 6;
    float insect_x[max_insects], insect_y[max_insects], insect_base_y[max_insects], insect_vx[max_insects], insect_wave_angle[max_insects];
    int insect_screen[max_insects];
    bool insect_alive[max_insects], insect_gone[max_insects], insect_facing_right[max_insects];
    int insect_spawned_count = 0;
    int insect_spawn_timer = 35;
    init_flying_insects(insect_alive, insect_gone, max_insects);

    // Coin setup
    Texture coin_texture;
    coin_texture.loadFromFile("Data/coin_flip_96x16.png");
    int raw_coin_sheet_w = (int)coin_texture.getSize().x;
    int raw_coin_sheet_h = (int)coin_texture.getSize().y;
    if (raw_coin_sheet_w <= 0) raw_coin_sheet_w = 96;
    if (raw_coin_sheet_h <= 0) raw_coin_sheet_h = 16;

    const int coin_frame_w = raw_coin_sheet_w / 6;
    const int coin_frame_h = raw_coin_sheet_h;
    const float coin_scale = 36.0f / (float)coin_frame_h;
    const float coin_radius = (coin_frame_h * coin_scale) * 0.5f;
    Sprite coin_sprite;
    coin_sprite.setTexture(coin_texture, true);

    const int max_coins = 32;
    float coin_x[max_coins], coin_y[max_coins], coin_vy[max_coins];
    int coin_frame[max_coins], coin_anim_timer[max_coins], coin_pickup_delay[max_coins];
    bool coin_active[max_coins];
    int coin_next_slot = 0;
    init_coins(coin_active, coin_frame, coin_anim_timer, coin_pickup_delay, max_coins);

    Event event;
    while (window.isOpen()) {
        int prev_screen = current_screen;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Escape)) {
            window.close();
        }

        elapsed_frames++;

        player_kneel(player_y, player_height, stand_height, kneel_height, is_kneeling, on_ground, player_x, player_width, current_screen, is_on_ladder, level_data, piece_count);
        player_movement(player_x, player_y, player_height, velocity_y, on_ground, is_kneeling, facing_right, is_moving, was_against_wall, jump_key_released, hit_sound, walk_speed, jump_velocity, player_width, current_screen, max_screens, is_on_ladder, level_data, piece_count);

        if (current_screen != prev_screen) {
            is_on_ladder = false;
            init_coins(coin_active, coin_frame, coin_anim_timer, coin_pickup_delay, max_coins);

            // If Quinn moved forward to a new screen, bring any unkilled enemies
            // from earlier screens ahead to Quinn's right so Quinn never has to go back.
            if (current_screen > prev_screen) {
                for (int i = 0; i < max_crawlers; i++) {
                    if (crawler_alive[i] && !crawler_gone[i] && crawler_screen[i] < current_screen) {
                        int target_scr = current_screen;
                        crawler_x[i] = spawn_right_of_quinn_x(player_x, player_width, crawler_width, current_screen, max_screens, target_scr);
                        crawler_screen[i] = target_scr;
                        crawler_y[i] = (float)(-crawler_height);
                        crawler_vy[i] = 0.0f;
                        crawler_on_ground[i] = false;
                        crawler_vx[i] = -2.4f;
                        crawler_facing_right[i] = false;
                    }
                }
                for (int i = 0; i < max_blue_enemies; i++) {
                    if (blue_alive[i] && !blue_gone[i] && blue_screen[i] < current_screen) {
                        int target_scr = current_screen;
                        blue_x[i] = spawn_right_of_quinn_x(player_x, player_width, blue_width, current_screen, max_screens, target_scr);
                        blue_screen[i] = target_scr;
                        blue_y[i] = (float)(-blue_height);
                        blue_vx[i] = 0.0f;
                        blue_vy[i] = 0.0f;
                        blue_on_ground[i] = false;
                        blue_facing_right[i] = false;
                        blue_jump_timer[i] = 20 + rand() % 35;
                    }
                }
                for (int i = 0; i < max_insects; i++) {
                    if (insect_alive[i] && !insect_gone[i] && insect_screen[i] < current_screen) {
                        insect_screen[i] = current_screen;
                        insect_x[i] = (float)(screen_x - insect_width);
                        insect_vx[i] = -3.2f;
                        insect_facing_right[i] = false;
                    }
                }
            }
        }

        player_gravity(player_y, velocity_y, on_ground, hit_sound, gravity, terminal_velocity, player_height, player_x, player_width, current_screen, is_on_ladder, level_data, piece_count);

        if (player_y > playfield_bottom + 40.0f) {
            player_x = respawn_x;
            float safe_floor = find_floor(level_data, piece_count, current_screen, respawn_x, respawn_x + player_width, 0.0f, playfield_bottom);
            if (safe_floor < 0.0f) safe_floor = (float)ground_y;
            player_y = safe_floor - player_height;
            velocity_y = 0.0f;
            on_ground = true;
            is_on_ladder = false;
            play_hit_sound(hit_sound);
        }

        update_player_whip(is_whipping, was_q_pressed, whip_frame, whip_timer, whip_delay, whip_sound);
        update_whip_hitbox(is_whipping, is_kneeling, on_ground, facing_right, whip_frame, player_x, player_y, player_width, player_height, whip_hitbox_active, whip_box_x, whip_box_y, whip_box_w, whip_box_h);

        check_whip_hits(whip_hitbox_active, whip_box_x, whip_box_y, whip_box_w, whip_box_h, current_screen,
                        crawler_x, crawler_y, crawler_screen, crawler_alive, crawler_gone, max_crawlers, crawler_width, crawler_height,
                        blue_x, blue_y, blue_screen, blue_alive, blue_gone, max_blue_enemies, blue_width, blue_height,
                        insect_x, insect_y, insect_screen, insect_alive, insect_gone, max_insects, insect_width, insect_height,
                        coin_x, coin_y, coin_vy, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                        hit_sound);

        // Spawn exact level counts sequentially in order, always ahead (to the right) of Quinn:
        // 1) 4 spiked crawlers -> 2) 5 blue jumping enemies -> 3) 6 flying insects
        if (elapsed_frames >= initial_enemy_delay) {
            if (crawler_spawned_count < max_crawlers) {
                spawn_next_crawler(crawler_spawned_count, crawler_spawn_timer, player_x, player_width, crawler_x, crawler_y, crawler_vx, crawler_vy, crawler_screen, crawler_alive, crawler_gone, crawler_facing_right, crawler_on_ground, max_crawlers, crawler_width, crawler_height, current_screen, max_screens);
            } else if (blue_spawned_count < max_blue_enemies) {
                spawn_next_blue_enemy(blue_spawned_count, blue_spawn_timer, player_x, player_width, blue_x, blue_y, blue_vx, blue_vy, blue_jump_timer, blue_screen, blue_alive, blue_gone, blue_facing_right, blue_on_ground, max_blue_enemies, blue_width, blue_height, current_screen, max_screens);
            } else if (insect_spawned_count < max_insects) {
                spawn_next_flying_insect(insect_spawned_count, insect_spawn_timer, player_x, player_width, insect_x, insect_y, insect_base_y, insect_vx, insect_wave_angle, insect_screen, insect_alive, insect_gone, insect_facing_right, max_insects, insect_width, insect_height, current_screen, max_screens, ground_y);
            }
        }

        update_crawlers(crawler_x, crawler_y, crawler_vx, crawler_vy, crawler_screen, crawler_alive, crawler_gone, crawler_facing_right, crawler_on_ground, max_crawlers, crawler_width, crawler_height, gravity, terminal_velocity, current_screen, max_screens, level_data, piece_count);
        update_blue_enemies(player_x, blue_x, blue_y, blue_vx, blue_vy, blue_jump_timer, blue_screen, blue_alive, blue_gone, blue_facing_right, blue_on_ground, max_blue_enemies, blue_width, blue_height, gravity, terminal_velocity, current_screen, max_screens, level_data, piece_count);
        update_flying_insects(insect_x, insect_y, insect_base_y, insect_vx, insect_wave_angle, insect_screen, insect_alive, insect_gone, insect_facing_right, max_insects, insect_width, insect_height, current_screen, max_screens, ground_y);

        update_coins(coin_x, coin_y, coin_vy, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, max_coins, gravity * 0.55f, current_screen, coin_radius, player_x, player_y, player_width, player_height, score, coin_sound, level_data, piece_count);

        update_player_sprite(player_sprite, run_texture, stand_whip_texture, run_whip_texture, crouch_whip_texture, is_moving, on_ground, is_kneeling, is_whipping, whip_frame, run_step, anim_timer, anim_delay, frame_width, frame_height, foot_height);

        float scale_x = facing_right ? player_scale : -player_scale;
        player_sprite.setScale(scale_x, player_scale);

        float visual_width = frame_width * player_scale;
        float draw_x = facing_right
            ? player_x + (player_width - visual_width) / 2.0f
            : player_x + (player_width + visual_width) / 2.0f;

        float draw_y = player_y + player_height - foot_height * player_scale;
        player_sprite.setPosition(draw_x, draw_y);

        window.clear();
        display_background(window, bg_sprite, hud_bar);
        draw_level(window, level_sprite,
                   block_texture, pillar_textures, pillar_texture_count, ladder_texture,
                   level_data, piece_count, current_screen);
        // Display enemies in sequential order:
        // 1) Spiked crawlers -> 2) Blue jumping enemies -> 3) Flying insects
        display_crawlers(window, crawler_sprite, crawler_texture, crawler_x, crawler_y, crawler_screen, crawler_alive, crawler_gone, crawler_facing_right, max_crawlers, crawler_width, current_screen, crawler_scale);
        display_blue_enemies(window, blue_sprite, blue_stand_texture, blue_jump_texture, blue_x, blue_y, blue_screen, blue_alive, blue_gone, blue_facing_right, blue_on_ground, max_blue_enemies, blue_width, current_screen, blue_scale);
        display_flying_insects(window, insect_sprite, insect_texture, insect_x, insect_y, insect_screen, insect_alive, insect_gone, insect_facing_right, max_insects, insect_width, current_screen, insect_scale);
        display_coins(window, coin_sprite, coin_texture, coin_x, coin_y, coin_frame, coin_active, max_coins, coin_frame_w, coin_frame_h, coin_scale);
        window.draw(player_sprite);
        window.draw(hud_bar);

        window.display();
    }

    coin_sound.stop();
    whip_sound.stop();
    hit_sound.stop();
    level_music.stop();
    return 0;
}

void display_background(RenderWindow& window, Sprite& bg_sprite, RectangleShape& hud_bar) {
    window.draw(bg_sprite);
    window.draw(hud_bar);
}

void draw_level(RenderWindow& window, Sprite& sprite,
                Texture& block_texture,
                Texture pillar_textures[], const int pillar_texture_count,
                Texture& ladder_texture,
                float level_data[][MAX_PIECES][5], int piece_count[], int current_screen) {
    const int s = current_screen - 1;
    const int pillar_start_by_screen[4] = { 0, 4, 10, 1 };
    int pillar_index = pillar_start_by_screen[s] % max(1, pillar_texture_count);

    // Draw order: supports first, then the floor/platform blocks, then the ladder.
    const int draw_order[4] = { 2, 1, 4, 6 };

    for (int order = 0; order < 4; ++order) {
        const int wanted = draw_order[order];
        for (int i = 0; i < piece_count[s]; ++i) {
            const int type = (int)level_data[s][i][0];
            if (type != wanted) continue;

            const float x = level_data[s][i][1] * TILE;
            const float y = level_data[s][i][2] * TILE;
            const float w = level_data[s][i][3] * TILE;
            const float h = level_data[s][i][4] * TILE;

            if (type == 1 || type == 4) {
                const Vector2u size = block_texture.getSize();
                if (size.x == 0 || size.y == 0) continue;

                const float scale = min(1.05f, h / (float)size.y);
                if (scale <= 0.0f) continue;
                const float tile_w = size.x * scale;
                const float tile_h = size.y * scale;
                if (tile_w <= 0.0f || tile_h <= 0.0f) continue;

                sprite.setTexture(block_texture, true);
                sprite.setColor(Color::White);

                for (float dy = 0.0f; dy < h - 0.01f; dy += tile_h) {
                    const int source_h = max(1, min((int)size.y,
                        (int)ceil(min((float)size.y, (h - dy) / scale))));
                    for (float dx = 0.0f; dx < w - 0.01f; dx += tile_w) {
                        const int source_w = max(1, min((int)size.x,
                            (int)ceil(min((float)size.x, (w - dx) / scale))));
                        sprite.setTextureRect(IntRect(0, 0, source_w, source_h));
                        sprite.setScale(scale, scale);
                        sprite.setPosition(x + dx, y + dy);
                        window.draw(sprite);
                    }
                }
            }
            else if (type == 2) {
                if (pillar_texture_count <= 0) continue;
                Texture& pillar_texture = pillar_textures[pillar_index % pillar_texture_count];
                ++pillar_index;

                const Vector2u size = pillar_texture.getSize();
                if (size.x == 0 || size.y == 0) continue;

                const float scale = min(w / (float)size.x, h / (float)size.y);
                if (scale <= 0.0f) continue;
                const float drawn_w = size.x * scale;
                const float drawn_h = size.y * scale;

                sprite.setTexture(pillar_texture, true);
                sprite.setTextureRect(IntRect(0, 0, (int)size.x, (int)size.y));
                sprite.setScale(scale, scale);
                sprite.setColor(Color::White);
                sprite.setPosition(x + (w - drawn_w) * 0.5f,
                                   y + (h - drawn_h) * 0.5f);
                window.draw(sprite);
            }
            else if (type == 6) {
                const Vector2u size = ladder_texture.getSize();
                if (size.x == 0 || size.y == 0) continue;

                const float scale = w / (float)size.x;
                if (scale <= 0.0f) continue;
                const int source_h = max(1, (int)ceil(h / scale));

                sprite.setTexture(ladder_texture, true);
                sprite.setTextureRect(IntRect(0, 0, (int)size.x, source_h));
                sprite.setScale(scale, scale);
                sprite.setColor(Color::White);
                sprite.setPosition(x, y);
                window.draw(sprite);
            }
        }
    }
}

// Solid collision against the block1 floor/platform pieces (1/4) and pillars (2)
bool check_solid_collision(float level_data[][MAX_PIECES][5], int piece_count[], int screen, float left, float right, float top, float bottom) {
    int s = screen - 1;
    for (int i = 0; i < piece_count[s]; i++) {
        int type = (int)level_data[s][i][0];
        if (type != 1 && type != 2 && type != 4) {
            continue;
        }

        float ox0 = level_data[s][i][1] * TILE;
        float oy0 = level_data[s][i][2] * TILE;
        float ox1 = ox0 + level_data[s][i][3] * TILE;
        float oy1 = oy0 + level_data[s][i][4] * TILE;

        if ((type == 1 || type == 4) && bottom <= oy0 + 4.0f) {
            continue;
        }

        if (right > ox0 && left < ox1 && bottom > oy0 + 2.0f && top < oy1) {
            return true;
        }
    }
    return false;
}

float find_floor(float level_data[][MAX_PIECES][5], int piece_count[], int screen, float left, float right, float old_bottom, float new_bottom) {
    int s = screen - 1;
    float best = -1.0f;

    for (int i = 0; i < piece_count[s]; i++) {
        int type = (int)level_data[s][i][0];
        if (type != 1 && type != 4) {
            continue;
        }

        float x0 = level_data[s][i][1] * TILE;
        float x1 = x0 + level_data[s][i][3] * TILE;
        float top = level_data[s][i][2] * TILE;

        bool over_it = (right > x0 + 2.0f && left < x1 - 2.0f);
        if (over_it && old_bottom <= top + 20.0f && new_bottom >= top) {
            if (best < 0.0f || top < best) {
                best = top;
            }
        }
    }
    return best;
}

float find_ceiling(float level_data[][MAX_PIECES][5], int piece_count[], int screen, float left, float right, float old_top, float new_top) {
    int s = screen - 1;
    float best = -1.0f;

    for (int i = 0; i < piece_count[s]; i++) {
        int type = (int)level_data[s][i][0];
        if (type != 1 && type != 4) {
            continue;
        }

        float x0 = level_data[s][i][1] * TILE;
        float x1 = x0 + level_data[s][i][3] * TILE;
        float bottom = (level_data[s][i][2] + level_data[s][i][4]) * TILE;

        bool under_it = (right > x0 + 4.0f && left < x1 - 4.0f);
        if (under_it && old_top >= bottom - 12.0f && new_top <= bottom) {
            if (best < 0.0f || bottom > best) {
                best = bottom;
            }
        }
    }
    return best;
}

bool find_ladder(float level_data[][MAX_PIECES][5], int piece_count[], int screen, float x, float& top_y, float& bottom_y, float& middle_x) {
    int s = screen - 1;

    for (int i = 0; i < piece_count[s]; i++) {
        if ((int)level_data[s][i][0] != 6) {
            continue;
        }

        float x0 = level_data[s][i][1] * TILE;
        float x1 = x0 + level_data[s][i][3] * TILE;
        if (x >= x0 - 8.0f && x <= x1 + 8.0f) {
            top_y = level_data[s][i][2] * TILE;
            bottom_y = top_y + level_data[s][i][4] * TILE;
            middle_x = (x0 + x1) / 2.0f;
            return true;
        }
    }
    return false;
}

// Spawn strictly on Quinn's right (where Quinn is yet to go), never on Quinn's left.
// If Quinn is already near the right edge of the current screen, place the enemy
// on the upcoming screen to the right so Quinn meets it while advancing forward.
float spawn_right_of_quinn_x(float player_x, int player_width, int enemy_width, int current_screen, int max_screens, int& target_screen) {
    float quinn_right = player_x + (float)player_width;
    float min_x = quinn_right + 100.0f;
    float max_x = (float)(screen_x - enemy_width - 28);

    if (min_x < max_x) {
        target_screen = current_screen;
        int room = (int)(max_x - min_x);
        if (room < 1) room = 1;
        return min_x + (float)(rand() % room);
    }

    if (current_screen < max_screens) {
        target_screen = current_screen + 1;
        float next_min_x = 180.0f;
        float next_max_x = (float)(screen_x - enemy_width - 28);
        if (next_max_x <= next_min_x) return next_min_x;
        int room = (int)(next_max_x - next_min_x);
        if (room < 1) room = 1;
        return next_min_x + (float)(rand() % room);
    }

    target_screen = current_screen;
    float right_limit = (float)(screen_x - enemy_width);
    return (quinn_right <= right_limit) ? right_limit : max(quinn_right, max_x);
}

void play_hit_sound(Sound& hit_sound) {
    if (hit_sound.getBuffer() == nullptr) return;
    hit_sound.play();
    Time duration = hit_sound.getBuffer()->getDuration();
    Time offset = milliseconds(80);
    if (duration > offset) {
        hit_sound.setPlayingOffset(offset);
    }
}

void player_kneel(float& player_y, int& player_height, const int stand_height, const int kneel_height, bool& is_kneeling, bool on_ground, float player_x, int player_width, int current_screen, bool is_on_ladder, float level_data[][MAX_PIECES][5], int piece_count[]) {
    bool kneel_pressed = Keyboard::isKeyPressed(Keyboard::Down);

    float ladder_top = 0.0f, ladder_bottom = 0.0f, ladder_middle = 0.0f;
    if (find_ladder(level_data, piece_count, current_screen, player_x + player_width / 2.0f, ladder_top, ladder_bottom, ladder_middle)) {
        float feet_y = player_y + player_height;
        if (feet_y >= ladder_top - 8.0f && feet_y <= ladder_bottom + 8.0f) {
            kneel_pressed = false;
        }
    }
    if (is_on_ladder) {
        kneel_pressed = false;
    }

    if (kneel_pressed && on_ground && !is_kneeling) {
        is_kneeling = true;
        player_y += (stand_height - kneel_height);
        player_height = kneel_height;
    } else if (!kneel_pressed && is_kneeling) {
        float standing_y = player_y - (stand_height - kneel_height);
        if (standing_y >= 0.0f && !check_solid_collision(level_data, piece_count, current_screen, player_x, player_x + player_width, standing_y, player_y + player_height)) {
            player_y = standing_y;
            player_height = stand_height;
            is_kneeling = false;
        }
    }
}

void player_movement(float& player_x, float& player_y, const int player_height, float& velocity_y, bool& on_ground, bool is_kneeling, bool& facing_right, bool& is_moving, bool& was_against_wall, bool& jump_key_released, Sound& hit_sound, const float walk_speed, const float jump_velocity, const int player_width, int& current_screen, const int max_screens, bool& is_on_ladder, float level_data[][MAX_PIECES][5], int piece_count[]) {
    float current_speed = is_kneeling ? walk_speed * 0.65f : walk_speed;
    float move_x = 0.0f;

    if (Keyboard::isKeyPressed(Keyboard::Left)) {
        move_x -= current_speed;
        if (is_on_ladder) { is_on_ladder = false; velocity_y = 0.0f; }
    }
    if (Keyboard::isKeyPressed(Keyboard::Right)) {
        move_x += current_speed;
        if (is_on_ladder) { is_on_ladder = false; velocity_y = 0.0f; }
    }

    bool up_pressed = Keyboard::isKeyPressed(Keyboard::Up);
    bool down_pressed = Keyboard::isKeyPressed(Keyboard::Down);

    float ladder_top = 0.0f, ladder_bottom = 0.0f, ladder_middle = 0.0f;
    bool near_ladder = find_ladder(level_data, piece_count, current_screen, player_x + player_width / 2.0f, ladder_top, ladder_bottom, ladder_middle);
    float feet_y = player_y + player_height;

    if (!near_ladder || feet_y < ladder_top - 12.0f || feet_y > ladder_bottom + 12.0f) {
        is_on_ladder = false;
    }

    if (near_ladder && !is_on_ladder) {
        if (up_pressed && feet_y > ladder_top + 4.0f && feet_y <= ladder_bottom + 8.0f) {
            is_on_ladder = true;
        } else if (down_pressed && feet_y >= ladder_top - 8.0f && feet_y <= ladder_top + 8.0f) {
            is_on_ladder = true;
        }
        if (is_on_ladder) {
            player_x = ladder_middle - player_width / 2.0f;
            velocity_y = 0.0f;
            on_ground = false;
        }
    }

    if (is_on_ladder) {
        velocity_y = 0.0f;
        if (up_pressed) velocity_y = -4.5f;
        else if (down_pressed) velocity_y = 4.5f;

        float next_feet = feet_y + velocity_y;
        if (velocity_y < 0.0f && next_feet <= ladder_top) {
            player_y = ladder_top - player_height;
            velocity_y = 0.0f;
            is_on_ladder = false;
            on_ground = true;
        } else if (velocity_y > 0.0f && next_feet >= ladder_bottom) {
            player_y = ladder_bottom - player_height;
            velocity_y = 0.0f;
            is_on_ladder = false;
            on_ground = true;
        }
    }

    if (move_x < 0.0f) {
        facing_right = false;
        is_moving = true;
    } else if (move_x > 0.0f) {
        facing_right = true;
        is_moving = true;
    } else {
        is_moving = false;
    }

    bool hit_edge = false;
    if (move_x != 0.0f) {
        float step = (move_x > 0.0f) ? 1.0f : -1.0f;
        float remaining = fabs(move_x);
        while (remaining > 0.0f) {
            float delta = (remaining > 1.0f) ? step : step * remaining;
            float candidate_x = player_x + delta;
            if (!check_solid_collision(level_data, piece_count, current_screen, candidate_x, candidate_x + player_width, player_y, player_y + player_height)) {
                player_x = candidate_x;
                remaining -= fabs(delta);
            } else {
                hit_edge = true;
                break;
            }
        }
    }

    if (player_x < 0.0f) {
        if (current_screen > 1) {
            current_screen--;
            player_x = (float)(screen_x - player_width - 10.0f);
        } else {
            player_x = 0.0f;
            hit_edge = true;
        }
    } else if (player_x + player_width > screen_x) {
        if (current_screen < max_screens) {
            current_screen++;
            player_x = 20.0f;
        } else {
            player_x = (float)(screen_x - player_width);
            hit_edge = true;
        }
    }

    if (hit_edge && !was_against_wall) {
        play_hit_sound(hit_sound);
    }
    was_against_wall = hit_edge;

    if (!up_pressed) {
        jump_key_released = true;
    }

    if (up_pressed && jump_key_released && on_ground && !is_kneeling && !is_on_ladder) {
        velocity_y = jump_velocity;
        on_ground = false;
        jump_key_released = false;
    }
}

void player_gravity(float& player_y, float& velocity_y, bool& on_ground, Sound& hit_sound, const float gravity, const float terminal_velocity, const int player_height, float player_x, int player_width, int current_screen, bool& is_on_ladder, float level_data[][MAX_PIECES][5], int piece_count[]) {
    if (is_on_ladder) {
        player_y += velocity_y;
        return;
    }

    bool was_on_ground = on_ground;
    float next_y = player_y + velocity_y;

    if (velocity_y < 0.0f) {
        float ceiling_bottom = find_ceiling(level_data, piece_count, current_screen, player_x, player_x + player_width, player_y, next_y);
        if (ceiling_bottom >= 0.0f) {
            player_y = ceiling_bottom;
            velocity_y = 0.0f;
        } else {
            player_y = next_y;
            on_ground = false;
            velocity_y += gravity;
        }
    } else {
        float landing_top = find_floor(level_data, piece_count, current_screen, player_x, player_x + player_width, player_y + player_height, next_y + player_height);
        if (landing_top >= 0.0f) {
            on_ground = true;
            player_y = landing_top - player_height;
            velocity_y = 0.0f;
            if (!was_on_ground) {
                play_hit_sound(hit_sound);
            }
        } else {
            player_y = next_y;
            on_ground = false;
            velocity_y += gravity;
            if (velocity_y > terminal_velocity) {
                velocity_y = terminal_velocity;
            }
        }
    }
}

void update_player_whip(bool& is_whipping, bool& was_q_pressed, int& whip_frame, int& whip_timer, const int whip_delay, Sound& whip_sound) {
    bool q_pressed = Keyboard::isKeyPressed(Keyboard::Q);

    if (q_pressed && !was_q_pressed && !is_whipping) {
        is_whipping = true;
        whip_frame = 0;
        whip_timer = 0;
        whip_sound.play();
    }
    was_q_pressed = q_pressed;

    if (is_whipping) {
        whip_timer++;
        if (whip_timer >= whip_delay) {
            whip_timer = 0;
            whip_frame++;
            if (whip_frame >= 5) {
                is_whipping = false;
                whip_frame = 0;
            }
        }
    }
}

void update_player_sprite(Sprite& player_sprite, Texture& run_texture, Texture& stand_whip_texture, Texture& run_whip_texture, Texture& crouch_whip_texture, bool is_moving, bool on_ground, bool is_kneeling, bool is_whipping, int whip_frame, int& run_step, int& anim_timer, const int anim_delay, int& frame_width, int& frame_height, int& foot_height) {
    if (is_whipping) {
        frame_width = 49;
        frame_height = 48;
        foot_height = 44;

        if (is_kneeling && on_ground) {
            player_sprite.setTexture(crouch_whip_texture);
        } else if (on_ground && is_moving) {
            player_sprite.setTexture(run_whip_texture);
        } else {
            player_sprite.setTexture(stand_whip_texture);
        }

        player_sprite.setTextureRect(IntRect(whip_frame * frame_width, 0, frame_width, frame_height));
        return;
    }

    player_sprite.setTexture(run_texture);
    frame_height = 42;
    foot_height = 42;

    if (is_kneeling && on_ground) {
        run_step = 0;
        anim_timer = 0;
        frame_width = 20;
        player_sprite.setTextureRect(IntRect(195, 0, frame_width, frame_height));
    } else if (on_ground && is_moving) {
        anim_timer++;
        if (anim_timer >= anim_delay) {
            anim_timer = 0;
            run_step = (run_step + 1) % 4;
        }

        int run_x[4] = {36, 75, 100, 136};
        int run_w[4] = {25, 15, 26, 15};
        frame_width = run_w[run_step];
        player_sprite.setTextureRect(IntRect(run_x[run_step], 0, frame_width, frame_height));
    } else {
        run_step = 0;
        anim_timer = 0;
        frame_width = 18;
        player_sprite.setTextureRect(IntRect(1, 0, frame_width, frame_height));
    }
}

void update_whip_hitbox(bool is_whipping, bool is_kneeling, bool on_ground, bool facing_right, int whip_frame, float player_x, float player_y, int player_width, int player_height, bool& whip_hitbox_active, float& whip_box_x, float& whip_box_y, float& whip_box_w, float& whip_box_h) {
    if (!is_whipping || (whip_frame != 3 && whip_frame != 4)) {
        whip_hitbox_active = false;
        whip_box_w = 0.0f;
        whip_box_h = 0.0f;
        return;
    }

    int local_x = 0, local_y = 0, local_w = 0, local_h = 0;
    if (is_kneeling && on_ground) {
        if (whip_frame == 3) { local_x = 25; local_y = 9;  local_w = 20; local_h = 23; }
        else                 { local_x = 31; local_y = 35; local_w = 18; local_h = 13; }
    } else {
        if (whip_frame == 3) { local_x = 25; local_y = 0;  local_w = 20; local_h = 25; }
        else                 { local_x = 31; local_y = 26; local_w = 17; local_h = 16; }
    }

    const float spr_scale = 2.65f;
    const float visual_width = 49.0f * spr_scale;
    const float sprite_top_y = player_y + player_height - 44.0f * spr_scale;

    whip_hitbox_active = true;
    whip_box_w = local_w * spr_scale;
    whip_box_h = local_h * spr_scale;
    whip_box_y = sprite_top_y + local_y * spr_scale;

    if (facing_right) {
        float sprite_left_x = player_x + (player_width - visual_width) / 2.0f;
        whip_box_x = sprite_left_x + local_x * spr_scale;
    } else {
        float sprite_right_x = player_x + (player_width + visual_width) / 2.0f;
        whip_box_x = sprite_right_x - (local_x + local_w) * spr_scale;
    }
}

void check_whip_hits(bool whip_hitbox_active, float whip_box_x, float whip_box_y, float whip_box_w, float whip_box_h, int current_screen,
                     float crawler_x[], float crawler_y[], int crawler_screen[], bool crawler_alive[], bool crawler_gone[], const int max_crawlers, int crawler_width, int crawler_height,
                     float blue_x[], float blue_y[], int blue_screen[], bool blue_alive[], bool blue_gone[], const int max_blue_enemies, int blue_width, int blue_height,
                     float insect_x[], float insect_y[], int insect_screen[], bool insect_alive[], bool insect_gone[], const int max_insects, int insect_width, int insect_height,
                     float coin_x[], float coin_y[], float coin_vy[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], bool coin_active[], int& coin_next_slot, const int max_coins,
                     Sound& hit_sound) {
    if (!whip_hitbox_active) return;

    for (int i = 0; i < max_crawlers; i++) {
        if (!crawler_alive[i] || crawler_gone[i] || crawler_screen[i] != current_screen) continue;
        if (whip_box_x < crawler_x[i] + crawler_width &&
            whip_box_x + whip_box_w > crawler_x[i] &&
            whip_box_y < crawler_y[i] + crawler_height &&
            whip_box_y + whip_box_h > crawler_y[i]) {
            crawler_alive[i] = false;
            crawler_gone[i] = true;
            play_hit_sound(hit_sound);
        }
    }

    for (int i = 0; i < max_blue_enemies; i++) {
        if (!blue_alive[i] || blue_gone[i] || blue_screen[i] != current_screen) continue;
        if (whip_box_x < blue_x[i] + blue_width &&
            whip_box_x + whip_box_w > blue_x[i] &&
            whip_box_y < blue_y[i] + blue_height &&
            whip_box_y + whip_box_h > blue_y[i]) {
            blue_alive[i] = false;
            blue_gone[i] = true;
            spawn_coin(coin_x, coin_y, coin_vy, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                       blue_x[i] + blue_width * 0.5f, blue_y[i] + blue_height * 0.5f);
            play_hit_sound(hit_sound);
        }
    }

    for (int i = 0; i < max_insects; i++) {
        if (!insect_alive[i] || insect_gone[i] || insect_screen[i] != current_screen) continue;
        if (whip_box_x < insect_x[i] + insect_width &&
            whip_box_x + whip_box_w > insect_x[i] &&
            whip_box_y < insect_y[i] + insect_height &&
            whip_box_y + whip_box_h > insect_y[i]) {
            insect_alive[i] = false;
            insect_gone[i] = true;
            spawn_coin(coin_x, coin_y, coin_vy, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                       insect_x[i] + insect_width * 0.5f, insect_y[i] + insect_height * 0.5f);
            play_hit_sound(hit_sound);
        }
    }
}

void init_crawlers(bool crawler_alive[], bool crawler_gone[], const int max_crawlers) {
    for (int i = 0; i < max_crawlers; i++) {
        crawler_alive[i] = false;
        crawler_gone[i] = false;
    }
}

void spawn_next_crawler(int& spawned_count, int& spawn_timer, float player_x, int player_width, float crawler_x[], float crawler_y[], float crawler_vx[], float crawler_vy[], int crawler_screen[], bool crawler_alive[], bool crawler_gone[], bool crawler_facing_right[], bool crawler_on_ground[], const int max_crawlers, const int crawler_width, const int crawler_height, const int current_screen, const int max_screens) {
    if (spawned_count >= max_crawlers) return;
    if (spawn_timer > 0) { spawn_timer--; return; }

    int i = spawned_count;
    int target_screen = current_screen;
    crawler_alive[i] = true;
    crawler_gone[i] = false;
    crawler_x[i] = spawn_right_of_quinn_x(player_x, player_width, crawler_width, current_screen, max_screens, target_screen);
    crawler_screen[i] = target_screen;
    crawler_y[i] = (float)(-crawler_height);
    crawler_vy[i] = 0.0f;
    crawler_on_ground[i] = false;
    crawler_vx[i] = -2.4f;
    crawler_facing_right[i] = false;

    spawned_count++;
    spawn_timer = 80;
}

void update_crawlers(float crawler_x[], float crawler_y[], float crawler_vx[], float crawler_vy[], int crawler_screen[], bool crawler_alive[], bool crawler_gone[], bool crawler_facing_right[], bool crawler_on_ground[], const int max_crawlers, const int crawler_width, const int crawler_height, const float gravity, const float terminal_velocity, const int current_screen, const int max_screens, float level_data[][MAX_PIECES][5], int piece_count[]) {
    for (int i = 0; i < max_crawlers; i++) {
        if (!crawler_alive[i] || crawler_gone[i] || crawler_screen[i] != current_screen) continue;

        if (!crawler_on_ground[i]) {
            float old_bottom = crawler_y[i] + crawler_height;
            crawler_y[i] += crawler_vy[i];
            crawler_vy[i] += gravity;
            if (crawler_vy[i] > terminal_velocity) crawler_vy[i] = terminal_velocity;

            float floor_y = find_floor(level_data, piece_count, crawler_screen[i], crawler_x[i], crawler_x[i] + crawler_width, old_bottom, crawler_y[i] + crawler_height);
            if (floor_y >= 0.0f) {
                crawler_y[i] = floor_y - crawler_height;
                crawler_vy[i] = 0.0f;
                crawler_on_ground[i] = true;
            } else if (crawler_y[i] > screen_y) {
                crawler_alive[i] = false;
                crawler_gone[i] = true;
            }
        } else {
            crawler_x[i] += crawler_vx[i];
            float front_x = (crawler_vx[i] > 0.0f) ? crawler_x[i] + crawler_width : crawler_x[i];
            float feet_y = crawler_y[i] + crawler_height;

            // Reverse direction at block edges so crawlers patrol left to right on the blocks
            if (find_floor(level_data, piece_count, crawler_screen[i], front_x - 2.0f, front_x + 2.0f, feet_y - 1.0f, feet_y + 1.0f) < 0.0f) {
                crawler_x[i] -= crawler_vx[i];
                crawler_vx[i] = -crawler_vx[i];
                crawler_facing_right[i] = (crawler_vx[i] > 0.0f);
            }

            if (crawler_x[i] < 0.0f) {
                crawler_x[i] = 0.0f;
                crawler_vx[i] = -crawler_vx[i];
                crawler_facing_right[i] = true;
            } else if (crawler_x[i] + crawler_width > screen_x) {
                crawler_x[i] = (float)(screen_x - crawler_width);
                crawler_vx[i] = -crawler_vx[i];
                crawler_facing_right[i] = false;
            }
        }
    }
}

void display_crawlers(RenderWindow& window, Sprite& crawler_sprite, Texture& crawler_texture, float crawler_x[], float crawler_y[], int crawler_screen[], bool crawler_alive[], bool crawler_gone[], bool crawler_facing_right[], const int max_crawlers, const int crawler_width, const int current_screen, const float crawler_scale) {
    crawler_sprite.setTexture(crawler_texture, true);
    for (int i = 0; i < max_crawlers; i++) {
        if (!crawler_alive[i] || crawler_gone[i] || crawler_screen[i] != current_screen) continue;
        float scale_x = crawler_facing_right[i] ? crawler_scale : -crawler_scale;
        float draw_x = crawler_facing_right[i] ? crawler_x[i] : crawler_x[i] + crawler_width;
        crawler_sprite.setScale(scale_x, crawler_scale);
        crawler_sprite.setPosition(draw_x, crawler_y[i]);
        window.draw(crawler_sprite);
    }
}

void init_blue_enemies(bool blue_alive[], bool blue_gone[], const int max_blue_enemies) {
    for (int i = 0; i < max_blue_enemies; i++) {
        blue_alive[i] = false;
        blue_gone[i] = false;
    }
}

void spawn_next_blue_enemy(int& spawned_count, int& spawn_timer, float player_x, int player_width, float blue_x[], float blue_y[], float blue_vx[], float blue_vy[], int blue_jump_timer[], int blue_screen[], bool blue_alive[], bool blue_gone[], bool blue_facing_right[], bool blue_on_ground[], const int max_blue_enemies, const int blue_width, const int blue_height, const int current_screen, const int max_screens) {
    if (spawned_count >= max_blue_enemies) return;
    if (spawn_timer > 0) { spawn_timer--; return; }

    int i = spawned_count;
    int target_screen = current_screen;
    blue_alive[i] = true;
    blue_gone[i] = false;
    blue_x[i] = spawn_right_of_quinn_x(player_x, player_width, blue_width, current_screen, max_screens, target_screen);
    blue_screen[i] = target_screen;
    blue_y[i] = (float)(-blue_height);
    blue_vx[i] = 0.0f;
    blue_vy[i] = 0.0f;
    blue_on_ground[i] = false;
    blue_facing_right[i] = false;
    blue_jump_timer[i] = 20 + rand() % 35;

    spawned_count++;
    spawn_timer = 80;
}

void update_blue_enemies(float player_x, float blue_x[], float blue_y[], float blue_vx[], float blue_vy[], int blue_jump_timer[], int blue_screen[], bool blue_alive[], bool blue_gone[], bool blue_facing_right[], bool blue_on_ground[], const int max_blue_enemies, const int blue_width, const int blue_height, const float gravity, const float terminal_velocity, const int current_screen, const int max_screens, float level_data[][MAX_PIECES][5], int piece_count[]) {
    for (int i = 0; i < max_blue_enemies; i++) {
        if (!blue_alive[i] || blue_gone[i] || blue_screen[i] != current_screen) continue;

        if (blue_on_ground[i]) {
            blue_facing_right[i] = (player_x > blue_x[i]);
            if (blue_jump_timer[i] > 0) {
                blue_jump_timer[i]--;
            } else {
                float jump_speed_x = 2.6f + (float)(rand() % 15) / 10.0f;
                blue_vy[i] = -10.5f - (float)(rand() % 4);
                blue_vx[i] = blue_facing_right[i] ? jump_speed_x : -jump_speed_x;
                blue_on_ground[i] = false;
            }
        } else {
            blue_x[i] += blue_vx[i];
            if (blue_x[i] < 0.0f) {
                blue_x[i] = 0.0f;
                blue_vx[i] = -blue_vx[i];
                blue_facing_right[i] = true;
            } else if (blue_x[i] + blue_width > screen_x) {
                blue_x[i] = (float)(screen_x - blue_width);
                blue_vx[i] = -blue_vx[i];
                blue_facing_right[i] = false;
            }

            float old_bottom = blue_y[i] + blue_height;
            blue_y[i] += blue_vy[i];
            blue_vy[i] += gravity;
            if (blue_vy[i] > terminal_velocity) blue_vy[i] = terminal_velocity;

            float floor_y = -1.0f;
            if (blue_vy[i] >= 0.0f) {
                floor_y = find_floor(level_data, piece_count, blue_screen[i], blue_x[i], blue_x[i] + blue_width, old_bottom, blue_y[i] + blue_height);
            }
            if (floor_y >= 0.0f) {
                blue_y[i] = floor_y - blue_height;
                blue_vx[i] = 0.0f;
                blue_vy[i] = 0.0f;
                blue_on_ground[i] = true;
                blue_jump_timer[i] = 25 + rand() % 40;
            } else if (blue_y[i] > screen_y) {
                blue_alive[i] = false;
                blue_gone[i] = true;
            }
        }
    }
}

void display_blue_enemies(RenderWindow& window, Sprite& blue_sprite, Texture& blue_stand_texture, Texture& blue_jump_texture, float blue_x[], float blue_y[], int blue_screen[], bool blue_alive[], bool blue_gone[], bool blue_facing_right[], bool blue_on_ground[], const int max_blue_enemies, const int blue_width, const int current_screen, const float blue_scale) {
    for (int i = 0; i < max_blue_enemies; i++) {
        if (!blue_alive[i] || blue_gone[i] || blue_screen[i] != current_screen) continue;
        if (blue_on_ground[i]) blue_sprite.setTexture(blue_stand_texture, true);
        else blue_sprite.setTexture(blue_jump_texture, true);

        float scale_x = blue_facing_right[i] ? blue_scale : -blue_scale;
        float draw_x = blue_facing_right[i] ? blue_x[i] : blue_x[i] + blue_width;
        blue_sprite.setScale(scale_x, blue_scale);
        blue_sprite.setPosition(draw_x, blue_y[i]);
        window.draw(blue_sprite);
    }
}

void init_flying_insects(bool insect_alive[], bool insect_gone[], const int max_insects) {
    for (int i = 0; i < max_insects; i++) {
        insect_alive[i] = false;
        insect_gone[i] = false;
    }
}

void spawn_next_flying_insect(int& spawned_count, int& spawn_timer, float player_x, int player_width, float insect_x[], float insect_y[], float insect_base_y[], float insect_vx[], float insect_wave_angle[], int insect_screen[], bool insect_alive[], bool insect_gone[], bool insect_facing_right[], const int max_insects, const int insect_width, const int insect_height, const int current_screen, const int max_screens, const int ground_y) {
    if (spawned_count >= max_insects) return;
    if (spawn_timer > 0) { spawn_timer--; return; }

    int i = spawned_count;
    // Half of the previous flying height above the ground (ground_y)
    int min_fly_y = ground_y - (ground_y - 70) / 2;
    int max_fly_y = min(ground_y - (ground_y - 260) / 2, ground_y - insect_height - 45);
    if (max_fly_y <= min_fly_y) max_fly_y = min_fly_y + 1;

    int target_screen = current_screen;
    float right_spawn_x = (float)(screen_x - insect_width);
    if (player_x + (float)player_width + 120.0f >= right_spawn_x && current_screen < max_screens) {
        target_screen = current_screen + 1;
    }

    insect_alive[i] = true;
    insect_gone[i] = false;
    insect_screen[i] = target_screen;
    insect_base_y[i] = (float)(min_fly_y + rand() % (max_fly_y - min_fly_y));
    insect_wave_angle[i] = (float)(rand() % 628) / 100.0f;
    insect_y[i] = insect_base_y[i] + sin(insect_wave_angle[i]) * 45.0f;

    // Spawn from the right side ahead of Quinn (never on Quinn's left)
    insect_x[i] = right_spawn_x;
    insect_vx[i] = -3.2f;
    insect_facing_right[i] = false;

    spawned_count++;
    spawn_timer = 80;
}

void update_flying_insects(float insect_x[], float insect_y[], float insect_base_y[], float insect_vx[], float insect_wave_angle[], int insect_screen[], bool insect_alive[], bool insect_gone[], bool insect_facing_right[], const int max_insects, const int insect_width, const int insect_height, const int current_screen, const int max_screens, const int ground_y) {
    for (int i = 0; i < max_insects; i++) {
        if (!insect_alive[i] || insect_gone[i] || insect_screen[i] != current_screen) continue;
        insect_x[i] += insect_vx[i];

        if (insect_x[i] < 0.0f) {
            insect_x[i] = 0.0f;
            insect_vx[i] = -insect_vx[i];
            insect_facing_right[i] = true;
        } else if (insect_x[i] + insect_width > screen_x) {
            insect_x[i] = (float)(screen_x - insect_width);
            insect_vx[i] = -insect_vx[i];
            insect_facing_right[i] = false;
        }

        insect_wave_angle[i] += 0.07f;
        insect_y[i] = insect_base_y[i] + sin(insect_wave_angle[i]) * 45.0f;
        if (insect_y[i] < 0.0f) insect_y[i] = 0.0f;
        else if (insect_y[i] + insect_height > ground_y) insect_y[i] = (float)(ground_y - insect_height);
    }
}

void display_flying_insects(RenderWindow& window, Sprite& insect_sprite, Texture& insect_texture, float insect_x[], float insect_y[], int insect_screen[], bool insect_alive[], bool insect_gone[], bool insect_facing_right[], const int max_insects, const int insect_width, const int current_screen, const float insect_scale) {
    insect_sprite.setTexture(insect_texture, true);
    for (int i = 0; i < max_insects; i++) {
        if (!insect_alive[i] || insect_gone[i] || insect_screen[i] != current_screen) continue;
        float scale_x = insect_facing_right[i] ? insect_scale : -insect_scale;
        float draw_x = insect_facing_right[i] ? insect_x[i] : insect_x[i] + insect_width;
        insect_sprite.setScale(scale_x, insect_scale);
        insect_sprite.setPosition(draw_x, insect_y[i]);
        window.draw(insect_sprite);
    }
}

void init_coins(bool coin_active[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], const int max_coins) {
    for (int i = 0; i < max_coins; i++) {
        coin_active[i] = false;
        coin_frame[i] = 0;
        coin_anim_timer[i] = 0;
        coin_pickup_delay[i] = 0;
    }
}

void spawn_coin(float coin_x[], float coin_y[], float coin_vy[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], bool coin_active[], int& coin_next_slot, const int max_coins, float spawn_x, float spawn_y) {
    int slot = -1;
    for (int i = 0; i < max_coins; i++) { if (!coin_active[i]) { slot = i; break; } }
    if (slot == -1) { slot = coin_next_slot; coin_next_slot = (coin_next_slot + 1) % max_coins; }

    coin_active[slot] = true;
    coin_x[slot] = spawn_x;
    coin_y[slot] = spawn_y;
    coin_vy[slot] = -12.0f;
    coin_frame[slot] = 0;
    coin_anim_timer[slot] = 0;
    coin_pickup_delay[slot] = 20;
}

void update_coins(float coin_x[], float coin_y[], float coin_vy[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], bool coin_active[], const int max_coins, const float coin_gravity, const int current_screen, const float coin_radius, float player_x, float player_y, int player_width, int player_height, int& score, Sound& coin_sound, float level_data[][MAX_PIECES][5], int piece_count[]) {
    for (int i = 0; i < max_coins; i++) {
        if (!coin_active[i]) continue;
        if (coin_pickup_delay[i] > 0) coin_pickup_delay[i]--;

        coin_anim_timer[i]++;
        if (coin_anim_timer[i] >= 4) { coin_anim_timer[i] = 0; coin_frame[i] = (coin_frame[i] + 1) % 6; }

        float next_y = coin_y[i] + coin_vy[i];
        float coin_floor = -1.0f;
        if (coin_vy[i] >= 0.0f) {
            coin_floor = find_floor(level_data, piece_count, current_screen, coin_x[i] - coin_radius, coin_x[i] + coin_radius, coin_y[i] + coin_radius, next_y + coin_radius);
        }
        if (coin_floor >= 0.0f) {
            coin_y[i] = coin_floor - coin_radius;
            coin_vy[i] = 0.0f;
        } else {
            coin_y[i] = next_y;
            coin_vy[i] += coin_gravity;
            if (coin_y[i] - coin_radius > screen_y) { coin_active[i] = false; continue; }
        }

        if (coin_pickup_delay[i] <= 0) {
            float coin_left = coin_x[i] - coin_radius;
            float coin_top = coin_y[i] - coin_radius;
            float coin_size = coin_radius * 2.0f;
            if (player_x < coin_left + coin_size && player_x + player_width > coin_left &&
                player_y < coin_top + coin_size && player_y + player_height > coin_top) {
                coin_active[i] = false;
                score += 100;
                coin_sound.play();
            }
        }
    }
}

void display_coins(RenderWindow& window, Sprite& coin_sprite, Texture& coin_texture, float coin_x[], float coin_y[], int coin_frame[], bool coin_active[], const int max_coins, const int coin_frame_w, const int coin_frame_h, const float coin_scale) {
    coin_sprite.setTexture(coin_texture, false);
    coin_sprite.setOrigin(coin_frame_w * 0.5f, coin_frame_h * 0.5f);
    coin_sprite.setScale(coin_scale, coin_scale);
    for (int i = 0; i < max_coins; i++) {
        if (!coin_active[i]) continue;
        coin_sprite.setTextureRect(IntRect(coin_frame[i] * coin_frame_w, 0, coin_frame_w, coin_frame_h));
        coin_sprite.setPosition(coin_x[i], coin_y[i]);
        window.draw(coin_sprite);
    }
}