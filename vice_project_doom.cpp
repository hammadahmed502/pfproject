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
const int MAX_LEVELS = 5;
const int MAX_SCREENS = 4;
const int MAX_PIECES = 25;
// Reserve bottom HUD area
const float HUD_HEIGHT = 112.0f;

void display_background(RenderWindow&, Sprite&, Sprite&);
void draw_level(RenderWindow&, Sprite&, Texture&, Texture&,
                float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int, int);
void play_hit_sound(Sound&);
bool check_solid_collision(float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int, int, float, float, float, float);
float find_floor(float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int, int, float, float, float, float);
float find_ceiling(float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int, int, float, float, float, float);
bool find_ladder(float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int, int, float, float&, float&, float&);
float spawn_right_of_quinn_x(float, int, int, int, int, int&);

void player_kneel(float&, int&, const int, const int, bool&, bool, bool, float, int, int, int, bool, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS]);
void player_movement(float&, float&, const int, float&, bool&, bool, bool&, bool&, bool&, bool&, Sound&, const float, const float, const int, int&, const int, int&, const int, bool&, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS]);
void player_gravity(float&, float&, bool&, Sound&, const float, const float, const int, float, int, int, int, bool&, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS]);
void update_player_whip(bool&, bool, bool&, int&, int&, const int, Sound&);
void update_player_shoot(bool&, bool, bool, bool&, bool&, int&, int&, const int, int&, Sound&);
void update_player_sprite(Sprite&, Texture&, Texture&, Texture&, Texture&, Texture&, Texture&, Texture&, Texture&, bool, bool, bool, bool, int, bool, int, bool, int, int, bool, float, int&, int&, int&, int&, const int, int&, int&, int&);
void update_whip_hitbox(bool, bool, bool, bool, int, float, float, int, int, bool&, float&, float&, float&, float&, bool);
void check_whip_hits(bool, float, float, float, float, int,
                     float[], float[], int[], bool[], int[], int[], const int, int, int,
                     float[], float[], int[], bool[], int[], const int, int, int,
                     float[], float[], int[], bool[], int[], const int, int, int,
                     float[], float[], float[], int[], int[], int[], int[], bool[], int&, const int,
                     Sound&);

void init_bullets(bool[], const int);
void spawn_magnum_bullet(float[], float[], float[], int[], bool[], const int, float, float, int, int, bool, int, const float);
void update_magnum_bullets(float[], float[], float[], int[], bool[], const int, const float, const float, const int, const float,
                           float[], float[], int[], bool[], int[], int[], const int, int, int,
                           float[], float[], int[], bool[], int[], const int, int, int,
                           float[], float[], int[], bool[], int[], const int, int, int,
                           float[], float[], float[], int[], int[], int[], int[], bool[], int&, const int,
                           float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int, Sound&);
void display_magnum_bullets(RenderWindow&, float[], float[], int[], bool[], const int, int, float, float);

void init_crawlers(bool[], int[], int[], const int, const int);
void spawn_next_crawler(int&, int&, float, int, float[], float[], float[], float[], int[], bool[], bool[], int[], int[], const int, const int, const int, const int, const int, const int);
void update_crawlers(float[], float[], float[], float[], int[], bool[], bool[], int[], const int, const int, const int, const float, const float, const float, const int, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int,
                     float[], float[], float[], int[], int[], bool[], int&, const int);
void display_crawlers(RenderWindow&, Sprite&, Texture&, float[], float[], int[], bool[], int[], const int, const int, const int, const float);

void init_blue_enemies(bool[], int[], const int, const int);
void spawn_next_blue_enemy(int&, int&, float, int, float[], float[], float[], float[], int[], int[], bool[], bool[], int[], const int, const int, const int, const int, const int, const int);
void update_blue_enemies(float[], float[], float[], float[], int[], int[], bool[], bool[], const int, const int, const int, const float, const float, const float, const int, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int);
void display_blue_enemies(RenderWindow&, Sprite&, Texture&, Texture&, float[], float[], int[], bool[], bool[], const int, const int, const int, const float);

void init_flying_insects(bool[], int[], const int, const int);
void spawn_next_flying_insect(int&, int&, float, int, float[], float[], float[], float[], float[], int[], bool[], int[], const int, const int, const int, const int, const int, const int, const int);
void update_flying_insects(float[], float[], float[], float[], float[], int[], bool[], const int, const int, const int, const float, const int, const int);
void display_flying_insects(RenderWindow&, Sprite&, Texture&, float[], float[], int[], bool[], const int, const int, const int, const float);

// ==================== LEVEL 2 & 3 ENEMIES + SHARED FIREBALLS ====================
void init_leopards(bool[], int[], const int, const int);
void spawn_next_leopard(int&, int&, float, int, float[], float[], float[], float[], int[], int[], int[], bool[], bool[], bool[], int[], const int, const int, const int, const int, const int, const int);
void update_leopards(float[], float[], float[], float[], int[], int[], int[], bool[], bool[], bool[], const int, const int, const int, const float, const float, const float, const int, float, int, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int);
void display_leopards(RenderWindow&, Sprite&, Texture&, float[], float[], int[], int[], bool[], const int, const int, const int, const int, const float);

void init_green_shooters(bool[], int[], const int, const int);
void spawn_next_green_shooter(int&, int&, float, int, float[], float[], float[], int[], int[], int[], int[], bool[], bool[], int[], const int, const int, const int, const int, const int, const int);
void update_green_shooters(float[], float[], float[], int[], int[], int[], int[], bool[], bool[], const int, const int, const int, const float, const float, const float, const int, float, int,
                           float[], float[], float[], int[], bool[], bool[], const int, Sound&, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int);
void display_green_shooters(RenderWindow&, Sprite&, Texture&, float[], float[], int[], int[], bool[], const int, const int, const int, const int, const float);

void init_tribal_warriors(bool[], int[], const int, const int);
void spawn_next_tribal_warrior(int&, int&, float, int, float[], float[], float[], float[], int[], int[], int[], bool[], bool[], int[], const int, const int, const int, const int, const int, const int);
void update_tribal_warriors(float[], float[], float[], float[], int[], int[], int[], bool[], bool[], const int, const int, const int, const float, const float, const float, const int, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int);
void display_tribal_warriors(RenderWindow&, Sprite&, Texture&, float[], float[], int[], int[], bool[], const int, const int, const int, const int, const float);

void init_leaping_fish(bool[], int[], const int, const int);
void spawn_next_leaping_fish(int&, int&, float, int, float[], float[], float[], float[], float[], int[], int[], bool[], bool[], int[], const int, const int, const int, const int, const int, const int, const int);
void update_leaping_fish(float[], float[], float[], float[], float[], int[], int[], bool[], bool[], const int, const int, const int, const float, const float, const int, const int, float, int,
                         float[], float[], float[], int[], bool[], bool[], const int, Sound&);
void display_leaping_fish(RenderWindow&, Sprite&, Texture&, float[], float[], float[], int[], bool[], const int, const int, const int, const int, const float);

void init_fireballs(bool[], const int);
void spawn_fireball(float[], float[], float[], int[], bool[], bool[], const int, float, float, float, int, bool, Sound&);
void update_fireballs(float[], float[], float[], int[], int[], int[], bool[], bool[], const int, const float, const float, const float, const int,
                      float, float, int, int, int&, int&, int,
                      float[], float[], int[], bool[], int[], const int, int, int,
                      float[], float[], int[], bool[], int[], const int, int, int,
                      float[], float[], int[], bool[], int[], const int, int, int,
                      float[], float[], int[], bool[], int[], const int, int, int,
                      float[], float[], int[], bool[], int[], const int, int, int,
                      float[], float[], float[], int[], int[], int[], int[], bool[], int&, const int,
                      float[], float[], float[], int[], int[], bool[], int&, const int,
                      float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int, Sound&, Sound&);
void display_fireballs(RenderWindow&, Sprite&, Texture&, float[], float[], int[], int[], bool[], const int, const int, const int, const int, const float);

void init_coins(bool[], int[], int[], int[], int[], const int);
void spawn_coin(float[], float[], float[], int[], int[], int[], int[], bool[], int&, const int, float, float, int);
void update_coins(float[], float[], float[], int[], int[], int[], int[], bool[], const int, const float, const int, const float, float, float, int, int, Sound&, int&, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int);
void display_coins(RenderWindow&, Sprite&, Texture&, float[], float[], int[], int[], bool[], const int, const int, const int, const int, const float);

void init_refills(bool[], int[], int[], const int);
void spawn_refill(float[], float[], float[], int[], int[], bool[], int&, const int, float, float, int);
void update_refills(float[], float[], float[], int[], int[], bool[], const int, const float, const int,
                    float, float, int, int, int&, const int, int&, Sound&, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int);
void display_refills(RenderWindow&, Sprite&, Texture&, float[], float[], int[], bool[], const int, int);

void init_level_powerups(float[], float[], float[], int[], int[], int[], bool[], const int, const int);
void update_level_powerups(float[], float[], float[], int[], int[], int[], bool[], const int, const float, const int,
                           float, float, int, int, int&, int&, int&, bool, Sound&, float[][MAX_SCREENS][MAX_PIECES][5], int[][MAX_SCREENS], int);
void display_level_powerups(RenderWindow&, Sprite&, Texture&, float[], float[], int[], bool[], const int, int, float);

// Bottom HUD (NES VICE style)
void number_to_text(int, int, char[]);
void draw_hud_text(RenderWindow&, Font&, const char[], float, float, unsigned int);
void draw_hud_rect(RenderWindow&, float, float, float, float, Color);
void draw_hud_bar(RenderWindow&, float, float, int, int, Color, Color, float, float);
void display_hud(RenderWindow&, Font&, bool, Sprite&, Texture&, Texture&, Texture&, Texture&, const int, const int, int, int, int, int, int, int, int, int, int, const int, float, float);
void display_level_cleared(RenderWindow&, Font&, bool, int, int, float);

void detonate_grenade(int g, float grenade_x[], float grenade_y[], float grenade_w, float grenade_h,
                      int grenade_screen[], bool grenade_exploding[], int grenade_blast_timer[],
                      const float blast_radius, const int blast_damage,
                      float crawler_x[], float crawler_y[], int crawler_screen[], bool crawler_alive[], int crawler_hp[], int crawler_death_timer[], const int max_crawlers, int crawler_width, int crawler_height,
                      float blue_x[], float blue_y[], int blue_screen[], bool blue_alive[], int blue_hp[], const int max_blue_enemies, int blue_width, int blue_height,
                      float insect_x[], float insect_y[], int insect_screen[], bool insect_alive[], int insect_hp[], const int max_insects, int insect_width, int insect_height,
                      float coin_x[], float coin_y[], float coin_vy[], int coin_screen[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], bool coin_active[], int& coin_next_slot, const int max_coins,
                      Sound& grenade_explosion_sound);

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
    // Ground top is y=24*TILE (672px). The bottom HUD bar begins at y=784px.
    int piece_count[MAX_LEVELS][MAX_SCREENS] = {
        { 5, 6, 5, 6 }, // Level 1
        { 5, 6, 5, 6 }, // Level 2
        { 5, 6, 5, 6 }, // Level 3 (Cavern)
        { 5, 6, 5, 6 }, // Level 4
        { 5, 6, 5, 6 }  // Level 5
    };
    float level_data[MAX_LEVELS][MAX_SCREENS][MAX_PIECES][5] = {
        {   // ==================== LEVEL 1 ====================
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
        },
        {   // ==================== LEVEL 2 ====================
            {   // SCREEN 1
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  3.0f, 18.0f,  7.5f,  1.45f },
                { 4, 23.5f, 18.0f, 15.0f,  1.45f },
                { 4,  6.5f, 12.5f,  8.0f,  1.45f },
                { 6, 22.05f, 18.0f, 1.45f,  6.0f }
            },
            {   // SCREEN 2
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.2f, 18.0f,  7.2f,  1.45f },
                { 4, 24.5f, 18.0f, 14.5f,  1.45f },
                { 4,  5.0f, 12.4f,  7.6f,  1.45f },
                { 6,  3.55f, 12.4f, 1.45f, 11.6f },
                { 6, 23.05f, 18.0f, 1.45f,  6.0f }
            },
            {   // SCREEN 3
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  3.2f, 18.4f,  6.5f,  1.45f },
                { 4, 25.0f, 18.4f, 14.0f,  1.45f },
                { 4,  6.8f, 13.0f,  7.0f,  1.45f },
                { 6, 23.55f, 18.4f, 1.45f,  5.6f }
            },
            {   // SCREEN 4
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.5f, 18.0f,  6.8f,  1.45f },
                { 4, 24.8f, 18.0f, 14.2f,  1.45f },
                { 4,  5.5f, 12.6f,  7.5f,  1.45f },
                { 6,  4.05f, 12.6f, 1.45f, 11.4f },
                { 6, 23.35f, 18.0f, 1.45f,  6.0f }
            }
        },
        {   // ==================== LEVEL 3 (CAVERN) ====================
            {   // SCREEN 1
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.5f, 18.2f,  6.5f,  1.45f },
                { 4, 24.8f, 18.2f, 14.2f,  1.45f },
                { 4,  5.6f, 12.8f,  7.0f,  1.45f },
                { 6, 23.35f, 18.2f, 1.45f,  5.8f }
            },
            {   // SCREEN 2
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.4f, 18.0f,  7.2f,  1.45f },
                { 4, 24.5f, 18.0f, 14.5f,  1.45f },
                { 4,  5.0f, 12.4f,  7.6f,  1.45f },
                { 6,  3.55f, 12.4f, 1.45f, 11.6f },
                { 6, 23.05f, 18.0f, 1.45f,  6.0f }
            },
            {   // SCREEN 3
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.4f, 18.4f,  6.2f,  1.45f },
                { 4, 25.0f, 18.4f, 14.0f,  1.45f },
                { 4,  6.4f, 13.0f,  6.8f,  1.45f },
                { 6, 23.55f, 18.4f, 1.45f,  5.6f }
            },
            {   // SCREEN 4
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.5f, 18.0f,  6.8f,  1.45f },
                { 4, 24.8f, 18.0f, 14.2f,  1.45f },
                { 4,  5.5f, 12.6f,  7.5f,  1.45f },
                { 6,  4.05f, 12.6f, 1.45f, 11.4f },
                { 6, 23.35f, 18.0f, 1.45f,  6.0f }
            }
        },
        {   // ==================== LEVEL 4 ====================
            {   // SCREEN 1
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.5f, 18.2f,  6.5f,  1.45f },
                { 4, 24.8f, 18.2f, 14.2f,  1.45f },
                { 4,  5.6f, 12.8f,  7.0f,  1.45f },
                { 6, 23.35f, 18.2f, 1.45f,  5.8f }
            },
            {   // SCREEN 2
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.4f, 18.0f,  7.2f,  1.45f },
                { 4, 24.5f, 18.0f, 14.5f,  1.45f },
                { 4,  5.0f, 12.4f,  7.6f,  1.45f },
                { 6,  3.55f, 12.4f, 1.45f, 11.6f },
                { 6, 23.05f, 18.0f, 1.45f,  6.0f }
            },
            {   // SCREEN 3
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.4f, 18.4f,  6.2f,  1.45f },
                { 4, 25.0f, 18.4f, 14.0f,  1.45f },
                { 4,  6.4f, 13.0f,  6.8f,  1.45f },
                { 6, 23.55f, 18.4f, 1.45f,  5.6f }
            },
            {   // SCREEN 4
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.5f, 18.0f,  6.8f,  1.45f },
                { 4, 24.8f, 18.0f, 14.2f,  1.45f },
                { 4,  5.5f, 12.6f,  7.5f,  1.45f },
                { 6,  4.05f, 12.6f, 1.45f, 11.4f },
                { 6, 23.35f, 18.0f, 1.45f,  6.0f }
            }
        },
        {   // ==================== LEVEL 5 ====================
            {   // SCREEN 1
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.5f, 18.2f,  6.5f,  1.45f },
                { 4, 24.8f, 18.2f, 14.2f,  1.45f },
                { 4,  5.6f, 12.8f,  7.0f,  1.45f },
                { 6, 23.35f, 18.2f, 1.45f,  5.8f }
            },
            {   // SCREEN 2
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.4f, 18.0f,  7.2f,  1.45f },
                { 4, 24.5f, 18.0f, 14.5f,  1.45f },
                { 4,  5.0f, 12.4f,  7.6f,  1.45f },
                { 6,  3.55f, 12.4f, 1.45f, 11.6f },
                { 6, 23.05f, 18.0f, 1.45f,  6.0f }
            },
            {   // SCREEN 3
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.4f, 18.4f,  6.2f,  1.45f },
                { 4, 25.0f, 18.4f, 14.0f,  1.45f },
                { 4,  6.4f, 13.0f,  6.8f,  1.45f },
                { 6, 23.55f, 18.4f, 1.45f,  5.6f }
            },
            {   // SCREEN 4
                { 1,  0.0f, 24.0f, 40.55f, 1.45f },
                { 4,  2.5f, 18.0f,  6.8f,  1.45f },
                { 4, 24.8f, 18.0f, 14.2f,  1.45f },
                { 4,  5.5f, 12.6f,  7.5f,  1.45f },
                { 6,  4.05f, 12.6f, 1.45f, 11.4f },
                { 6, 23.35f, 18.0f, 1.45f,  6.0f }
            }
        }
    };

   const float playfield_bottom = (float)screen_y - HUD_HEIGHT; // 784.0f
    const int ground_y = (int)(24 * TILE); // 672px (direct ground coordinates)
    const float respawn_x = 90.0f;

    // Dark rectangle background for the entire bottom HUD area.
    const float hud_top = (float)(ground_y + TILE);
    Texture dark_rec_texture;
    if (!dark_rec_texture.loadFromFile("Data/dark_rec.png")) {
        cerr << "Failed to load Data/dark_rec.png" << endl;
    }
    Sprite dark_rec_sprite(dark_rec_texture);
    const unsigned int dark_rec_width = dark_rec_texture.getSize().x;
    const unsigned int dark_rec_height = dark_rec_texture.getSize().y;
    if (dark_rec_width > 0 && dark_rec_height > 0) {
        dark_rec_sprite.setScale((float)screen_x / (float)dark_rec_width,
                                 ((float)screen_y - hud_top) / (float)dark_rec_height);
    }
    dark_rec_sprite.setPosition(0.0f, hud_top);

    Texture bg_texture, bg_level3_texture;
    bg_texture.loadFromFile("Data/bg.png");
    bg_level3_texture.loadFromFile("Data/level_3_bg.png");
    Sprite bg_sprite;
    auto apply_level_background = [&](int level) {
        Texture& active_tex = (level == 3) ? bg_level3_texture : bg_texture;
        bg_sprite.setTexture(active_tex, true);
        const unsigned int w = active_tex.getSize().x;
        const unsigned int h = active_tex.getSize().y;
        if (w > 0 && h > 0) {
            const float scale = max((float)screen_x / (float)w,
                                    playfield_bottom / (float)h);
            bg_sprite.setScale(scale, scale);
            bg_sprite.setPosition(((float)screen_x - w * scale) * 0.5f,
                                  (playfield_bottom - h * scale) * 0.5f);
        }
    };

    Texture block_texture;
    Texture ladder_texture;

    block_texture.loadFromFile("Data/block1.png");
    ladder_texture.loadFromFile("Data/lv_ladder.png");
    ladder_texture.setRepeated(true);

    Sprite level_sprite;

    Music level_music;
    level_music.openFromFile("Data/mus.wav");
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

    SoundBuffer magnum_buffer;
    if (!magnum_buffer.loadFromFile("Data/gunshot.wav")) {
        magnum_buffer.loadFromFile("Data/whip.wav");
    }
    Sound magnum_sound(magnum_buffer);
    magnum_sound.setVolume(65);

    SoundBuffer coin_buffer;
    coin_buffer.loadFromFile("Data/collect.wav");
    Sound coin_sound(coin_buffer);
    coin_sound.setVolume(60);

    // Player (Quinn) setup
    const int stand_height = 96;
    const int kneel_height = 68;
    const int player_width = 48;
    int player_height = stand_height;
    int current_level = 1;
    const int max_levels = MAX_LEVELS;
    int current_screen = 1;
    const int max_screens = MAX_SCREENS;
    apply_level_background(current_level);
    bool is_on_ladder = false;

    // Health & Power-up state
    const int base_max_hp = 100;
    int player_hp = base_max_hp;
    int player_invuln_timer = 0;
    int screen_transition_timer = 0;
    const int screen_transition_duration = 12;
    int level_cleared_timer = 0;
    const int level_cleared_duration = 180; // 3 seconds at 60 FPS
    int damage_reduction_timer = 0; // Chicken: 75% incoming damage reduction for 4s (240 frames)
    int time_dilation_timer = 0;    // Clock: enemies & bullets move at 50% speed for 7s (420 frames)
    int magnum_boost_timer = 0;     // Refill: temporary 2x damage boost for .44 Magnum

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

    // Plasma Whip state (Key: Q)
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

    // .44 Magnum Revolver state (Key: E)
    const int max_magnum_ammo = 10;
    int magnum_ammo = max_magnum_ammo;
    const int magnum_base_damage = 10;

    bool is_shooting = false;
    bool was_e_pressed = false;
    bool bullet_spawned_this_shot = false;
    int shoot_frame = 0;
    int shoot_timer = 0;
    const int shoot_delay = 6;

    const int max_bullets = 10;
    float bullet_x[max_bullets], bullet_y[max_bullets], bullet_vx[max_bullets];
    int bullet_screen[max_bullets];
    bool bullet_active[max_bullets];
    const float bullet_width = 14.0f;
    const float bullet_height = 6.0f;
    const float bullet_speed = 16.0f;
    init_bullets(bullet_active, max_bullets);

    Texture run_texture, stand_whip_texture, run_whip_texture, crouch_whip_texture, stand_shoot_texture;
    run_texture.loadFromFile("Data/run.png");
    stand_whip_texture.loadFromFile("Data/stand_whip.png");
    run_whip_texture.loadFromFile("Data/run_whip.png");
    crouch_whip_texture.loadFromFile("Data/crouch_whip.png");
    stand_shoot_texture.loadFromFile("Data/stand_shoot.png");

    Texture ladder_climb_texture, ladder_whip_texture;
    ladder_climb_texture.loadFromFile("Data/ladder_climb.png");
    ladder_whip_texture.loadFromFile("Data/ladder_whip.png");
    int ladder_step = 2;
    int ladder_timer = 0;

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
    const int initial_enemy_delay = 450;
    int elapsed_frames = 0;

    // 1. Spiked Crawler setup (Level 1: 4)
    Texture crawler_texture;
    crawler_texture.loadFromFile("Data/spiked_crawler.png");
    int raw_crawler_width = (int)crawler_texture.getSize().x;
    int raw_crawler_height = (int)crawler_texture.getSize().y;

    const float crawler_scale = ((float)stand_height / (float)raw_crawler_height) * 0.78f;
    const int crawler_width = (int)(raw_crawler_width * crawler_scale + 0.5f);
    const int crawler_height = (int)(raw_crawler_height * crawler_scale + 0.5f);
    Sprite crawler_sprite(crawler_texture);

    const int max_crawlers = 4;
    const int crawler_max_hp = 10;
    float crawler_x[max_crawlers], crawler_y[max_crawlers], crawler_vx[max_crawlers], crawler_vy[max_crawlers];
    int crawler_screen[max_crawlers], crawler_hp[max_crawlers], crawler_death_timer[max_crawlers];
    bool crawler_alive[max_crawlers], crawler_on_ground[max_crawlers];
    int crawler_spawned_count = 0;
    int crawler_spawn_timer = 0;
    init_crawlers(crawler_alive, crawler_hp, crawler_death_timer, max_crawlers, crawler_max_hp);

    // 2. Blue Jumping Enemy setup (Level 1: 5, Level 3: 5)
    Texture blue_stand_texture, blue_jump_texture;
    blue_stand_texture.loadFromFile("Data/blue_jumping_enemy_1.png");
    blue_jump_texture.loadFromFile("Data/blue_jumping_enemy_2.png");
    int raw_blue_width = (int)blue_stand_texture.getSize().x;
    int raw_blue_height = (int)blue_stand_texture.getSize().y;

    const float blue_scale = ((float)stand_height / (float)raw_blue_height) * 0.92f;
    const int blue_width = (int)(raw_blue_width * blue_scale + 0.5f);
    const int blue_height = (int)(raw_blue_height * blue_scale + 0.5f);
    Sprite blue_sprite(blue_stand_texture);

    const int max_blue_enemies = 5;
    const int blue_max_hp = 20;
    float blue_x[max_blue_enemies], blue_y[max_blue_enemies], blue_vx[max_blue_enemies], blue_vy[max_blue_enemies];
    int blue_jump_timer[max_blue_enemies], blue_screen[max_blue_enemies], blue_hp[max_blue_enemies];
    bool blue_alive[max_blue_enemies], blue_on_ground[max_blue_enemies];
    int blue_spawned_count = 0;
    int blue_spawn_timer = 35;
    init_blue_enemies(blue_alive, blue_hp, max_blue_enemies, blue_max_hp);

    // 3. Flying Insect setup (Level 1: 6, Level 3: 7)
    Texture insect_texture;
    insect_texture.loadFromFile("Data/flying_insect.png");
    int raw_insect_width = (int)insect_texture.getSize().x;
    int raw_insect_height = (int)insect_texture.getSize().y;

    const float insect_scale = ((float)stand_height / (float)raw_insect_height) * 0.52f;
    const int insect_width = (int)(raw_insect_width * insect_scale + 0.5f);
    const int insect_height = (int)(raw_insect_height * insect_scale + 0.5f);
    Sprite insect_sprite(insect_texture);

    const int max_insects = 7;
    const int insect_max_hp = 10;
    float insect_x[max_insects], insect_y[max_insects], insect_base_y[max_insects], insect_vx[max_insects], insect_wave_angle[max_insects];
    int insect_screen[max_insects], insect_hp[max_insects];
    bool insect_alive[max_insects];
    int insect_spawned_count = 0;
    int insect_spawn_timer = 35;
    init_flying_insects(insect_alive, insect_hp, max_insects, insect_max_hp);

    // 4-8. Leopards, Green Shooters, Tribal Warriors, Leaping Fish & Shared Fireballs
    Texture leopard_texture, green_shooter_texture, tribal_warrior_texture, leaping_fish_texture, fireball_texture;
    leopard_texture.loadFromFile("Data/leopards.png");
    green_shooter_texture.loadFromFile("Data/green_enemies.png");
    tribal_warrior_texture.loadFromFile("Data/tribal_warrior.png");
    leaping_fish_texture.loadFromFile("Data/leaping_fish.png");
    fireball_texture.loadFromFile("Data/fireball.png");

    Sprite leopard_sprite(leopard_texture), green_shooter_sprite(green_shooter_texture),
           tribal_warrior_sprite(tribal_warrior_texture), leaping_fish_sprite(leaping_fish_texture),
           fireball_sprite(fireball_texture);

    const int leopard_frame_w = (int)leopard_texture.getSize().x / 4, leopard_frame_h = (int)leopard_texture.getSize().y;
    const float leopard_scale = 2.1f;
    const int leopard_width = (int)(leopard_frame_w * leopard_scale), leopard_height = (int)(leopard_frame_h * leopard_scale);

    const int shooter_frame_w = (int)green_shooter_texture.getSize().x / 4, shooter_frame_h = (int)green_shooter_texture.getSize().y;
    const float shooter_scale = 2.0f;
    const int shooter_width = (int)(shooter_frame_w * shooter_scale), shooter_height = (int)(shooter_frame_h * shooter_scale);

    const int warrior_frame_w = (int)tribal_warrior_texture.getSize().x / 5, warrior_frame_h = (int)tribal_warrior_texture.getSize().y;
    const float warrior_scale = 2.0f;
    const int warrior_width = (int)(warrior_frame_w * warrior_scale), warrior_height = (int)(warrior_frame_h * warrior_scale);

    const int fish_frame_w = (int)leaping_fish_texture.getSize().x / 2, fish_frame_h = (int)leaping_fish_texture.getSize().y;
    const float fish_scale = 2.0f;
    const int fish_width = (int)(fish_frame_w * fish_scale), fish_height = (int)(fish_frame_h * fish_scale);

    const int fb_frame_w = (int)fireball_texture.getSize().x / 4, fb_frame_h = (int)fireball_texture.getSize().y;
    const float fb_scale = 2.2f;
    const float fb_w = fb_frame_w * fb_scale, fb_h = fb_frame_h * fb_scale;

    const int max_leopards = 10, leopard_max_hp = 10;
    float leopard_x[max_leopards], leopard_y[max_leopards], leopard_vx[max_leopards], leopard_vy[max_leopards];
    int leopard_screen[max_leopards], leopard_frame[max_leopards], leopard_anim_timer[max_leopards], leopard_hp[max_leopards], prev_leopard_hp[max_leopards];
    bool leopard_alive[max_leopards], leopard_on_ground[max_leopards], leopard_pounced[max_leopards];
    int leopard_spawned_count = 0, leopard_spawn_timer = 0;
    init_leopards(leopard_alive, leopard_hp, max_leopards, leopard_max_hp);

    const int max_shooters = 4, shooter_max_hp = 20;
    float shooter_x[max_shooters], shooter_y[max_shooters], shooter_vy[max_shooters];
    int shooter_screen[max_shooters], shooter_shoot_timer[max_shooters], shooter_frame[max_shooters], shooter_anim_timer[max_shooters], shooter_hp[max_shooters], prev_shooter_hp[max_shooters];
    bool shooter_alive[max_shooters], shooter_on_ground[max_shooters];
    int shooter_spawned_count = 0, shooter_spawn_timer = 40;
    init_green_shooters(shooter_alive, shooter_hp, max_shooters, shooter_max_hp);

    const int max_warriors = 8, warrior_max_hp = 20;
    float warrior_x[max_warriors], warrior_y[max_warriors], warrior_vx[max_warriors], warrior_vy[max_warriors];
    int warrior_screen[max_warriors], warrior_frame[max_warriors], warrior_anim_timer[max_warriors], warrior_hp[max_warriors], prev_warrior_hp[max_warriors];
    bool warrior_alive[max_warriors], warrior_on_ground[max_warriors];
    int warrior_spawned_count = 0, warrior_spawn_timer = 60;
    init_tribal_warriors(warrior_alive, warrior_hp, max_warriors, warrior_max_hp);

    const int max_fish = 10, fish_max_hp = 10;
    float fish_x[max_fish], fish_y[max_fish], fish_base_y[max_fish], fish_vx[max_fish], fish_vy[max_fish];
    int fish_screen[max_fish], fish_leap_timer[max_fish], fish_hp[max_fish], prev_fish_hp[max_fish];
    bool fish_alive[max_fish], fish_shot_fired[max_fish];
    int fish_spawned_count = 0, fish_spawn_timer = 30;
    init_leaping_fish(fish_alive, fish_hp, max_fish, fish_max_hp);

    const int max_fireballs = 24;
    float fireball_x[max_fireballs], fireball_y[max_fireballs], fireball_vx[max_fireballs];
    int fireball_screen[max_fireballs], fireball_frame[max_fireballs], fireball_anim_timer[max_fireballs];
    bool fireball_active[max_fireballs], fireball_from_player[max_fireballs];
    init_fireballs(fireball_active, max_fireballs);
    for (int i = 0; i < max_fireballs; ++i) { fireball_frame[i] = 0; fireball_anim_timer[i] = 0; }

    bool was_f_pressed = false;
    int fireball_cooldown = 0;

    // Coin setup
    Texture coin_texture;
    coin_texture.loadFromFile("Data/coin_flip_96x16.png");
    int raw_coin_sheet_w = (int)coin_texture.getSize().x;
    int raw_coin_sheet_h = (int)coin_texture.getSize().y;

    const int coin_frame_w = raw_coin_sheet_w / 6;
    const int coin_frame_h = raw_coin_sheet_h;
    const float coin_scale = 36.0f / (float)coin_frame_h;
    const float coin_radius = (coin_frame_h * coin_scale) * 0.5f;
    Sprite coin_sprite;
    coin_sprite.setTexture(coin_texture, true);

    const int max_coins = 32;
    float coin_x[max_coins], coin_y[max_coins], coin_vy[max_coins];
    int coin_screen[max_coins], coin_frame[max_coins], coin_anim_timer[max_coins], coin_pickup_delay[max_coins];
    bool coin_active[max_coins];
    int coin_next_slot = 0;
    init_coins(coin_active, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, max_coins);
    for (int i = 0; i < max_coins; ++i) coin_active[i] = false;

    // Refill setup (Spiked Crawler & Leaping Fish reward)
    Texture refill_texture;
    refill_texture.loadFromFile("Data/refill.png");
    Sprite refill_sprite(refill_texture);
    const int max_refills = 16;
    float refill_x[max_refills], refill_y[max_refills], refill_vy[max_refills];
    int refill_screen[max_refills], refill_pickup_delay[max_refills];
    bool refill_active[max_refills];
    int refill_next_slot = 0;
    init_refills(refill_active, refill_screen, refill_pickup_delay, max_refills);

    // Clock & Chicken Power-Ups
    Texture clock_texture, chicken_texture;
    clock_texture.loadFromFile("Data/clock.png");
    chicken_texture.loadFromFile("Data/chicken.png");
    Sprite clock_sprite(clock_texture), chicken_sprite(chicken_texture);

    const int max_clocks = 2;
    float clock_x[max_clocks], clock_y[max_clocks], clock_vy[max_clocks];
    int clock_screen[max_clocks], clock_spawn_delay[max_clocks], clock_life_timer[max_clocks];
    bool clock_active[max_clocks];
    init_level_powerups(clock_x, clock_y, clock_vy, clock_screen, clock_spawn_delay, clock_life_timer, clock_active, max_clocks, max_screens);

    const int max_chickens = 2;
    float chicken_x[max_chickens], chicken_y[max_chickens], chicken_vy[max_chickens];
    int chicken_screen[max_chickens], chicken_spawn_delay[max_chickens], chicken_life_timer[max_chickens];
    bool chicken_active[max_chickens];
    init_level_powerups(chicken_x, chicken_y, chicken_vy, chicken_screen, chicken_spawn_delay, chicken_life_timer, chicken_active, max_chickens, max_screens);

    // Grenades
    Texture grenade_texture, crouch_throw_texture, explosion_texture;
    SoundBuffer grenade_explosion_buffer;
    grenade_explosion_buffer.loadFromFile("Data/explosion.wav");
    Sound grenade_explosion_sound(grenade_explosion_buffer);
    grenade_explosion_sound.setVolume(75);
    grenade_texture.loadFromFile("Data/grenade.png");
    crouch_throw_texture.loadFromFile("Data/crouch_throw.png");
    explosion_texture.loadFromFile("Data/explosion_impact.png");
    Sprite grenade_sprite(grenade_texture), explosion_sprite(explosion_texture);

    const int max_grenades = 3;
    int grenades_left = max_grenades;
    float grenade_x[max_grenades], grenade_y[max_grenades], grenade_vx[max_grenades], grenade_vy[max_grenades];
    float grenade_angle[max_grenades];
    int grenade_screen[max_grenades], grenade_fuse[max_grenades], grenade_blast_timer[max_grenades], grenade_air_timer[max_grenades];
    bool grenade_active[max_grenades], grenade_exploding[max_grenades], grenade_landed[max_grenades];
    for (int i = 0; i < max_grenades; ++i) {
        grenade_active[i] = false;
        grenade_exploding[i] = false;
        grenade_landed[i] = false;
        grenade_angle[i] = 0.0f;
        grenade_fuse[i] = grenade_blast_timer[i] = grenade_air_timer[i] = 0;
    }

    const float grenade_w = 22.0f;
    const float grenade_h = 22.0f;
    const float grenade_blast_radius = 300.0f;
    const int grenade_blast_damage = 40;
    const int grenade_blast_duration = 110;
    const int grenade_throw_frame_delay = 18;
    const int grenade_throw_total_frames = 4 * grenade_throw_frame_delay; // 72 frames

    bool was_g_pressed = false;
    bool is_grenade_throwing = false;
    int grenade_throw_timer = 0;
    bool grenade_spawned_this_throw = false;
    bool grenade_throw_facing_right = true;

    // ===== Bottom HUD state =====
    Font hud_font;
    bool hud_font_loaded = hud_font.loadFromFile("Data/PressStart2P-Regular.ttf");
    if (!hud_font_loaded) hud_font_loaded = hud_font.loadFromFile("Data/PressStart2P-Regular.otf");
    Texture hud_weapon_texture, hud_bullet_texture;
    hud_weapon_texture.loadFromFile("Data/bottom_images.png");
    hud_bullet_texture.loadFromFile("Data/bullet.png");
    Sprite hud_sprite;

    int score = 0;
    int coins_collected = 0;
    int prev_coins_collected = 0;
    int player_lives = 2;
    const int level_time_seconds = 300;
    int level_time_frames = level_time_seconds * 60;
    int selected_weapon = 0;
    const int score_per_crawler = 50;
    const int score_per_blue = 75;
    const int score_per_insect = 75;
    const int score_per_leopard = 100;
    const int score_per_shooter = 100;
    const int score_per_warrior = 125;
    const int score_per_fish = 100;
    const int score_per_coin = 100;

    int prev_crawler_hp[max_crawlers], prev_blue_hp[max_blue_enemies], prev_insect_hp[max_insects];
    for (int i = 0; i < max_crawlers; ++i) prev_crawler_hp[i] = crawler_hp[i];
    for (int i = 0; i < max_blue_enemies; ++i) prev_blue_hp[i] = blue_hp[i];
    for (int i = 0; i < max_insects; ++i) prev_insect_hp[i] = insect_hp[i];
    for (int i = 0; i < max_leopards; ++i) prev_leopard_hp[i] = leopard_hp[i];
    for (int i = 0; i < max_shooters; ++i) prev_shooter_hp[i] = shooter_hp[i];
    for (int i = 0; i < max_warriors; ++i) prev_warrior_hp[i] = warrior_hp[i];
    for (int i = 0; i < max_fish; ++i) prev_fish_hp[i] = fish_hp[i];

    Event event;
    while (window.isOpen()) {
        int prev_level = current_level;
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
        if (player_invuln_timer > 0) player_invuln_timer--;
        if (screen_transition_timer > 0) screen_transition_timer--;
        if (damage_reduction_timer > 0) damage_reduction_timer--;
        if (time_dilation_timer > 0) time_dilation_timer--;
        if (magnum_boost_timer > 0) magnum_boost_timer--;
        if (fireball_cooldown > 0) fireball_cooldown--;

        const float time_scale = (time_dilation_timer > 0) ? 0.5f : 1.0f;
        const int current_magnum_damage = (magnum_boost_timer > 0) ? (magnum_base_damage * 2) : magnum_base_damage;

        // Exact per-level enemy counts (Pages 8–10)
        const int lvl_crawlers = (current_level == 1) ? 4 : 0;
        const int lvl_blue     = (current_level == 1) ? 5 : ((current_level == 3) ? 5 : 0);
        const int lvl_insects  = (current_level == 1) ? 6 : ((current_level == 3) ? 7 : 0);
        const int lvl_leopards = (current_level == 2 || current_level == 3) ? 10 : 0;
        const int lvl_shooters = (current_level == 2) ? 4 : 0;
        const int lvl_warriors = (current_level == 2 || current_level == 3) ? 8 : 0;
        const int lvl_fish     = (current_level == 3) ? 10 : 0;

        player_kneel(player_y, player_height, stand_height, kneel_height, is_kneeling, on_ground, is_grenade_throwing, player_x, player_width, current_level, current_screen, is_on_ladder, level_data, piece_count);
        if (!is_grenade_throwing) {
            player_movement(player_x, player_y, player_height, velocity_y, on_ground, is_kneeling, facing_right, is_moving, was_against_wall, jump_key_released, hit_sound, walk_speed, jump_velocity, player_width, current_screen, max_screens, current_level, max_levels, is_on_ladder, level_data, piece_count);
        } else {
            facing_right = grenade_throw_facing_right;
            is_moving = false;
        }

        if (current_level != prev_level) {
            apply_level_background(current_level);
            char title_buf[36] = "VICE: Project Doom - Stage 2-1";
            title_buf[29] = (char)('0' + current_level);
            window.setTitle(title_buf);
            level_cleared_timer = level_cleared_duration;
            screen_transition_timer = screen_transition_duration;
            is_on_ladder = false;

            magnum_ammo = max_magnum_ammo;
            grenades_left = max_grenades;
            elapsed_frames = 0;

            init_bullets(bullet_active, max_bullets);
            init_fireballs(fireball_active, max_fireballs);

            init_crawlers(crawler_alive, crawler_hp, crawler_death_timer, max_crawlers, crawler_max_hp);
            crawler_spawned_count = 0; crawler_spawn_timer = 0;

            init_blue_enemies(blue_alive, blue_hp, max_blue_enemies, blue_max_hp);
            blue_spawned_count = 0; blue_spawn_timer = 35;

            init_flying_insects(insect_alive, insect_hp, max_insects, insect_max_hp);
            insect_spawned_count = 0; insect_spawn_timer = 35;

            init_leopards(leopard_alive, leopard_hp, max_leopards, leopard_max_hp);
            leopard_spawned_count = 0; leopard_spawn_timer = 0;

            init_green_shooters(shooter_alive, shooter_hp, max_shooters, shooter_max_hp);
            shooter_spawned_count = 0; shooter_spawn_timer = 40;

            init_tribal_warriors(warrior_alive, warrior_hp, max_warriors, warrior_max_hp);
            warrior_spawned_count = 0; warrior_spawn_timer = 60;

            init_leaping_fish(fish_alive, fish_hp, max_fish, fish_max_hp);
            fish_spawned_count = 0; fish_spawn_timer = 30;

            for (int i = 0; i < max_crawlers; ++i) prev_crawler_hp[i] = crawler_hp[i];
            for (int i = 0; i < max_blue_enemies; ++i) prev_blue_hp[i] = blue_hp[i];
            for (int i = 0; i < max_insects; ++i) prev_insect_hp[i] = insect_hp[i];
            for (int i = 0; i < max_leopards; ++i) prev_leopard_hp[i] = leopard_hp[i];
            for (int i = 0; i < max_shooters; ++i) prev_shooter_hp[i] = shooter_hp[i];
            for (int i = 0; i < max_warriors; ++i) prev_warrior_hp[i] = warrior_hp[i];
            for (int i = 0; i < max_fish; ++i) prev_fish_hp[i] = fish_hp[i];

            init_level_powerups(clock_x, clock_y, clock_vy, clock_screen, clock_spawn_delay, clock_life_timer, clock_active, max_clocks, max_screens);
            init_level_powerups(chicken_x, chicken_y, chicken_vy, chicken_screen, chicken_spawn_delay, chicken_life_timer, chicken_active, max_chickens, max_screens);
        } else if (current_screen != prev_screen) {
            screen_transition_timer = screen_transition_duration;
            is_on_ladder = false;
            init_bullets(bullet_active, max_bullets);
            init_fireballs(fireball_active, max_fireballs);
        }

        player_gravity(player_y, velocity_y, on_ground, hit_sound, gravity, terminal_velocity, player_height, player_x, player_width, current_level, current_screen, is_on_ladder, level_data, piece_count);

        update_player_whip(is_whipping, is_shooting, was_q_pressed, whip_frame, whip_timer, whip_delay, whip_sound);
        update_whip_hitbox(is_whipping, is_kneeling, on_ground, facing_right, whip_frame, player_x, player_y, player_width, player_height, whip_hitbox_active, whip_box_x, whip_box_y, whip_box_w, whip_box_h, is_on_ladder);

        check_whip_hits(whip_hitbox_active, whip_box_x, whip_box_y, whip_box_w, whip_box_h, current_screen,
                        crawler_x, crawler_y, crawler_screen, crawler_alive, crawler_hp, crawler_death_timer, lvl_crawlers, crawler_width, crawler_height,
                        blue_x, blue_y, blue_screen, blue_alive, blue_hp, lvl_blue, blue_width, blue_height,
                        insect_x, insect_y, insect_screen, insect_alive, insect_hp, lvl_insects, insect_width, insect_height,
                        coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                        hit_sound);

        // Whip hits on Level 2 & 3 enemies (Leopards, Green Shooters, Tribal Warriors -> coins; Leaping Fish -> refill)
        if (whip_hitbox_active) {
            for (int i = 0; i < lvl_leopards; i++) {
                if (leopard_alive[i] && leopard_screen[i] == current_screen &&
                    whip_box_x < leopard_x[i] + leopard_width && whip_box_x + whip_box_w > leopard_x[i] &&
                    whip_box_y < leopard_y[i] + leopard_height && whip_box_y + whip_box_h > leopard_y[i]) {
                    leopard_hp[i] = 0;
                    leopard_alive[i] = false;
                    spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                               leopard_x[i] + leopard_width * 0.5f, leopard_y[i] + leopard_height * 0.5f, leopard_screen[i]);
                    play_hit_sound(hit_sound);
                }
            }
            for (int i = 0; i < lvl_shooters; i++) {
                if (shooter_alive[i] && shooter_screen[i] == current_screen &&
                    whip_box_x < shooter_x[i] + shooter_width && whip_box_x + whip_box_w > shooter_x[i] &&
                    whip_box_y < shooter_y[i] + shooter_height && whip_box_y + whip_box_h > shooter_y[i]) {
                    shooter_hp[i] = 0;
                    shooter_alive[i] = false;
                    spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                               shooter_x[i] + shooter_width * 0.5f, shooter_y[i] + shooter_height * 0.5f, shooter_screen[i]);
                    play_hit_sound(hit_sound);
                }
            }
            for (int i = 0; i < lvl_warriors; i++) {
                if (warrior_alive[i] && warrior_screen[i] == current_screen &&
                    whip_box_x < warrior_x[i] + warrior_width && whip_box_x + whip_box_w > warrior_x[i] &&
                    whip_box_y < warrior_y[i] + warrior_height && whip_box_y + whip_box_h > warrior_y[i]) {
                    warrior_hp[i] = 0;
                    warrior_alive[i] = false;
                    spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                               warrior_x[i] + warrior_width * 0.5f, warrior_y[i] + warrior_height * 0.5f, warrior_screen[i]);
                    play_hit_sound(hit_sound);
                }
            }
            for (int i = 0; i < lvl_fish; i++) {
                if (fish_alive[i] && fish_screen[i] == current_screen &&
                    whip_box_x < fish_x[i] + fish_width && whip_box_x + whip_box_w > fish_x[i] &&
                    whip_box_y < fish_y[i] + fish_height && whip_box_y + whip_box_h > fish_y[i]) {
                    fish_hp[i] = 0;
                    fish_alive[i] = false;
                    spawn_refill(refill_x, refill_y, refill_vy, refill_screen, refill_pickup_delay, refill_active, refill_next_slot, max_refills,
                                 fish_x[i] + fish_width * 0.5f, fish_y[i] + fish_height * 0.5f, fish_screen[i]);
                    play_hit_sound(hit_sound);
                }
            }
        }

        update_player_shoot(is_shooting, is_whipping, is_on_ladder, was_e_pressed,
                            bullet_spawned_this_shot, shoot_frame, shoot_timer, shoot_delay,
                            magnum_ammo, magnum_sound);

        // Quinn's Fireball Power (Key: F)
        bool f_pressed = Keyboard::isKeyPressed(Keyboard::F);
        if (f_pressed && !was_f_pressed && fireball_cooldown <= 0 && !is_on_ladder) {
            float q_fb_x = facing_right ? (player_x + player_width + 10.0f) : (player_x - fb_w - 10.0f);
            float q_fb_y = player_y + player_height * 0.35f;
            spawn_fireball(fireball_x, fireball_y, fireball_vx, fireball_screen, fireball_active, fireball_from_player,
                           max_fireballs, q_fb_x, q_fb_y, facing_right ? 13.5f : -13.5f,
                           current_screen, true, grenade_explosion_sound);
            fireball_cooldown = 22;
        }
        was_f_pressed = f_pressed;

        // Grenade throw (Key: G)
        bool g_pressed = Keyboard::isKeyPressed(Keyboard::G);
        if (g_pressed && !was_g_pressed && !is_grenade_throwing && !is_whipping &&
            !is_shooting && !is_on_ladder && grenades_left > 0) {
            if (Keyboard::isKeyPressed(Keyboard::Left)) facing_right = false;
            else if (Keyboard::isKeyPressed(Keyboard::Right)) facing_right = true;

            is_grenade_throwing = true;
            grenade_throw_timer = 0;
            grenade_spawned_this_throw = false;
            grenade_throw_facing_right = facing_right;
            is_moving = false;
            grenades_left--;
        }
        was_g_pressed = g_pressed;

        if (is_grenade_throwing) {
            grenade_throw_timer++;
            if (grenade_throw_timer == grenade_throw_frame_delay * 2 && !grenade_spawned_this_throw) {
                for (int g = 0; g < max_grenades; ++g) {
                    if (grenade_active[g]) continue;
                    grenade_active[g] = true;
                    grenade_exploding[g] = false;
                    grenade_landed[g] = false;
                    grenade_screen[g] = current_screen;
                    grenade_x[g] = grenade_throw_facing_right ? (player_x + player_width + 4.0f) : (player_x - grenade_w - 4.0f);
                    grenade_y[g] = player_y + player_height - 46.0f;
                    grenade_vx[g] = grenade_throw_facing_right ? 12.5f : -12.5f;
                    grenade_vy[g] = -9.5f;
                    grenade_angle[g] = 0.0f;
                    grenade_air_timer[g] = 0;
                    grenade_fuse[g] = 120;
                    grenade_blast_timer[g] = 0;
                    grenade_spawned_this_throw = true;
                    break;
                }
            }
            if (grenade_throw_timer >= grenade_throw_total_frames) {
                is_grenade_throwing = false;
                grenade_throw_timer = 0;
            }
        }

        if (is_shooting && shoot_frame == 1 && !bullet_spawned_this_shot) {
            spawn_magnum_bullet(bullet_x, bullet_y, bullet_vx, bullet_screen, bullet_active, max_bullets,
                                player_x, player_y, player_width, player_height,
                                facing_right, current_screen, bullet_speed);
            bullet_spawned_this_shot = true;
            magnum_sound.play();
        }

        update_magnum_bullets(bullet_x, bullet_y, bullet_vx, bullet_screen, bullet_active, max_bullets,
                              bullet_width, bullet_height, current_magnum_damage, time_scale,
                              crawler_x, crawler_y, crawler_screen, crawler_alive, crawler_hp, crawler_death_timer, lvl_crawlers, crawler_width, crawler_height,
                              blue_x, blue_y, blue_screen, blue_alive, blue_hp, lvl_blue, blue_width, blue_height,
                              insect_x, insect_y, insect_screen, insect_alive, insect_hp, lvl_insects, insect_width, insect_height,
                              coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                              level_data, piece_count, current_level, hit_sound);

        // Magnum bullet hits on Level 2 & 3 enemies
        for (int i = 0; i < max_bullets; i++) {
            if (!bullet_active[i]) continue;
            for (int l = 0; l < lvl_leopards && bullet_active[i]; l++) {
                if (leopard_alive[l] && leopard_screen[l] == bullet_screen[i] &&
                    bullet_x[i] < leopard_x[l] + leopard_width && bullet_x[i] + bullet_width > leopard_x[l] &&
                    bullet_y[i] < leopard_y[l] + leopard_height && bullet_y[i] + bullet_height > leopard_y[l]) {
                    bullet_active[i] = false;
                    leopard_hp[l] -= current_magnum_damage;
                    if (leopard_hp[l] <= 0) {
                        leopard_alive[l] = false;
                        spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                                   leopard_x[l] + leopard_width * 0.5f, leopard_y[l] + leopard_height * 0.5f, leopard_screen[l]);
                    }
                    play_hit_sound(hit_sound);
                }
            }
            for (int s = 0; s < lvl_shooters && bullet_active[i]; s++) {
                if (shooter_alive[s] && shooter_screen[s] == bullet_screen[i] &&
                    bullet_x[i] < shooter_x[s] + shooter_width && bullet_x[i] + bullet_width > shooter_x[s] &&
                    bullet_y[i] < shooter_y[s] + shooter_height && bullet_y[i] + bullet_height > shooter_y[s]) {
                    bullet_active[i] = false;
                    shooter_hp[s] -= current_magnum_damage;
                    if (shooter_hp[s] <= 0) {
                        shooter_alive[s] = false;
                        spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                                   shooter_x[s] + shooter_width * 0.5f, shooter_y[s] + shooter_height * 0.5f, shooter_screen[s]);
                    }
                    play_hit_sound(hit_sound);
                }
            }
            for (int w = 0; w < lvl_warriors && bullet_active[i]; w++) {
                if (warrior_alive[w] && warrior_screen[w] == bullet_screen[i] &&
                    bullet_x[i] < warrior_x[w] + warrior_width && bullet_x[i] + bullet_width > warrior_x[w] &&
                    bullet_y[i] < warrior_y[w] + warrior_height && bullet_y[i] + bullet_height > warrior_y[w]) {
                    bullet_active[i] = false;
                    warrior_hp[w] -= current_magnum_damage;
                    if (warrior_hp[w] <= 0) {
                        warrior_alive[w] = false;
                        spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                                   warrior_x[w] + warrior_width * 0.5f, warrior_y[w] + warrior_height * 0.5f, warrior_screen[w]);
                    }
                    play_hit_sound(hit_sound);
                }
            }
            for (int f = 0; f < lvl_fish && bullet_active[i]; f++) {
                if (fish_alive[f] && fish_screen[f] == bullet_screen[i] &&
                    bullet_x[i] < fish_x[f] + fish_width && bullet_x[i] + bullet_width > fish_x[f] &&
                    bullet_y[i] < fish_y[f] + fish_height && bullet_y[i] + bullet_height > fish_y[f]) {
                    bullet_active[i] = false;
                    fish_hp[f] -= current_magnum_damage;
                    if (fish_hp[f] <= 0) {
                        fish_alive[f] = false;
                        spawn_refill(refill_x, refill_y, refill_vy, refill_screen, refill_pickup_delay, refill_active, refill_next_slot, max_refills,
                                     fish_x[f] + fish_width * 0.5f, fish_y[f] + fish_height * 0.5f, fish_screen[f]);
                    }
                    play_hit_sound(hit_sound);
                }
            }
        }

        // Spawn exact per-level quantities sequentially ahead of Quinn
        if (elapsed_frames >= initial_enemy_delay) {
            if (crawler_spawned_count < lvl_crawlers) {
                spawn_next_crawler(crawler_spawned_count, crawler_spawn_timer, player_x, player_width, crawler_x, crawler_y, crawler_vx, crawler_vy, crawler_screen, crawler_alive, crawler_on_ground, crawler_hp, crawler_death_timer, crawler_max_hp, lvl_crawlers, crawler_width, crawler_height, current_screen, max_screens);
            } else if (blue_spawned_count < lvl_blue) {
                spawn_next_blue_enemy(blue_spawned_count, blue_spawn_timer, player_x, player_width, blue_x, blue_y, blue_vx, blue_vy, blue_jump_timer, blue_screen, blue_alive, blue_on_ground, blue_hp, blue_max_hp, lvl_blue, blue_width, blue_height, current_screen, max_screens);
            } else if (insect_spawned_count < lvl_insects) {
                spawn_next_flying_insect(insect_spawned_count, insect_spawn_timer, player_x, player_width, insect_x, insect_y, insect_base_y, insect_vx, insect_wave_angle, insect_screen, insect_alive, insect_hp, insect_max_hp, lvl_insects, insect_width, insect_height, current_screen, max_screens, ground_y);
            }

            if (leopard_spawned_count < lvl_leopards) {
                spawn_next_leopard(leopard_spawned_count, leopard_spawn_timer, player_x, player_width, leopard_x, leopard_y, leopard_vx, leopard_vy, leopard_screen, leopard_frame, leopard_anim_timer, leopard_alive, leopard_on_ground, leopard_pounced, leopard_hp, leopard_max_hp, lvl_leopards, leopard_width, leopard_height, current_screen, max_screens);
            }
            if (shooter_spawned_count < lvl_shooters) {
                spawn_next_green_shooter(shooter_spawned_count, shooter_spawn_timer, player_x, player_width, shooter_x, shooter_y, shooter_vy, shooter_screen, shooter_shoot_timer, shooter_frame, shooter_anim_timer, shooter_alive, shooter_on_ground, shooter_hp, shooter_max_hp, lvl_shooters, shooter_width, shooter_height, current_screen, max_screens);
            }
            if (warrior_spawned_count < lvl_warriors) {
                spawn_next_tribal_warrior(warrior_spawned_count, warrior_spawn_timer, player_x, player_width, warrior_x, warrior_y, warrior_vx, warrior_vy, warrior_screen, warrior_frame, warrior_anim_timer, warrior_alive, warrior_on_ground, warrior_hp, warrior_max_hp, lvl_warriors, warrior_width, warrior_height, current_screen, max_screens);
            }
            if (fish_spawned_count < lvl_fish) {
                spawn_next_leaping_fish(fish_spawned_count, fish_spawn_timer, player_x, player_width, fish_x, fish_y, fish_base_y, fish_vx, fish_vy, fish_screen, fish_leap_timer, fish_alive, fish_shot_fired, fish_hp, fish_max_hp, lvl_fish, fish_width, fish_height, current_screen, max_screens, ground_y);
            }
        }

        update_crawlers(crawler_x, crawler_y, crawler_vx, crawler_vy, crawler_screen, crawler_alive, crawler_on_ground, crawler_death_timer, lvl_crawlers, crawler_width, crawler_height, gravity, terminal_velocity, time_scale, max_screens, level_data, piece_count, current_level,
                        refill_x, refill_y, refill_vy, refill_screen, refill_pickup_delay, refill_active, refill_next_slot, max_refills);
        update_blue_enemies(blue_x, blue_y, blue_vx, blue_vy, blue_jump_timer, blue_screen, blue_alive, blue_on_ground, lvl_blue, blue_width, blue_height, gravity, terminal_velocity, time_scale, max_screens, level_data, piece_count, current_level);
        update_flying_insects(insect_x, insect_y, insect_base_y, insect_vx, insect_wave_angle, insect_screen, insect_alive, lvl_insects, insect_width, insect_height, time_scale, max_screens, ground_y);

        update_leopards(leopard_x, leopard_y, leopard_vx, leopard_vy, leopard_screen, leopard_frame, leopard_anim_timer, leopard_alive, leopard_on_ground, leopard_pounced, lvl_leopards, leopard_width, leopard_height, gravity, terminal_velocity, time_scale, max_screens, player_x, current_screen, level_data, piece_count, current_level);
        update_green_shooters(shooter_x, shooter_y, shooter_vy, shooter_screen, shooter_shoot_timer, shooter_frame, shooter_anim_timer, shooter_alive, shooter_on_ground, lvl_shooters, shooter_width, shooter_height, gravity, terminal_velocity, time_scale, max_screens, player_x, current_screen, fireball_x, fireball_y, fireball_vx, fireball_screen, fireball_active, fireball_from_player, max_fireballs, grenade_explosion_sound, level_data, piece_count, current_level);
        update_tribal_warriors(warrior_x, warrior_y, warrior_vx, warrior_vy, warrior_screen, warrior_frame, warrior_anim_timer, warrior_alive, warrior_on_ground, lvl_warriors, warrior_width, warrior_height, gravity, terminal_velocity, time_scale, max_screens, level_data, piece_count, current_level);
        update_leaping_fish(fish_x, fish_y, fish_base_y, fish_vx, fish_vy, fish_screen, fish_leap_timer, fish_alive, fish_shot_fired, lvl_fish, fish_width, fish_height, gravity, time_scale, max_screens, ground_y, player_x, current_screen, fireball_x, fireball_y, fireball_vx, fireball_screen, fireball_active, fireball_from_player, max_fireballs, grenade_explosion_sound);

        update_fireballs(fireball_x, fireball_y, fireball_vx, fireball_screen, fireball_frame, fireball_anim_timer, fireball_active, fireball_from_player,
                         max_fireballs, fb_w, fb_h, time_scale, current_screen,
                         player_x, player_y, player_width, player_height, player_hp, player_invuln_timer, damage_reduction_timer,
                         leopard_x, leopard_y, leopard_screen, leopard_alive, leopard_hp, lvl_leopards, leopard_width, leopard_height,
                         shooter_x, shooter_y, shooter_screen, shooter_alive, shooter_hp, lvl_shooters, shooter_width, shooter_height,
                         warrior_x, warrior_y, warrior_screen, warrior_alive, warrior_hp, lvl_warriors, warrior_width, warrior_height,
                         fish_x, fish_y, fish_screen, fish_alive, fish_hp, lvl_fish, fish_width, fish_height,
                         insect_x, insect_y, insect_screen, insect_alive, insect_hp, lvl_insects, insect_width, insect_height,
                         coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                         refill_x, refill_y, refill_vy, refill_screen, refill_pickup_delay, refill_active, refill_next_slot, max_refills,
                         level_data, piece_count, current_level, hit_sound, grenade_explosion_sound);

        // Enemy contact damage check (includes Leopards, Green Shooters, Tribal Warriors & Leaping Fish)
        if (player_invuln_timer <= 0) {
            bool touched_enemy = false;
            for (int c = 0; c < lvl_crawlers && !touched_enemy; ++c) {
                if (crawler_alive[c] && crawler_death_timer[c] == 0 && crawler_screen[c] == current_screen &&
                    player_x < crawler_x[c] + crawler_width && player_x + player_width > crawler_x[c] &&
                    player_y < crawler_y[c] + crawler_height && player_y + player_height > crawler_y[c]) {
                    touched_enemy = true;
                }
            }
            for (int b = 0; b < lvl_blue && !touched_enemy; ++b) {
                if (blue_alive[b] && blue_screen[b] == current_screen &&
                    player_x < blue_x[b] + blue_width && player_x + player_width > blue_x[b] &&
                    player_y < blue_y[b] + blue_height && player_y + player_height > blue_y[b]) {
                    touched_enemy = true;
                }
            }
            for (int f = 0; f < lvl_insects && !touched_enemy; ++f) {
                if (insect_alive[f] && insect_screen[f] == current_screen &&
                    player_x < insect_x[f] + insect_width && player_x + player_width > insect_x[f] &&
                    player_y < insect_y[f] + insect_height && player_y + player_height > insect_y[f]) {
                    touched_enemy = true;
                }
            }
            for (int l = 0; l < lvl_leopards && !touched_enemy; ++l) {
                if (leopard_alive[l] && leopard_screen[l] == current_screen &&
                    player_x < leopard_x[l] + leopard_width && player_x + player_width > leopard_x[l] &&
                    player_y < leopard_y[l] + leopard_height && player_y + player_height > leopard_y[l]) {
                    touched_enemy = true;
                }
            }
            for (int s = 0; s < lvl_shooters && !touched_enemy; ++s) {
                if (shooter_alive[s] && shooter_screen[s] == current_screen &&
                    player_x < shooter_x[s] + shooter_width && player_x + player_width > shooter_x[s] &&
                    player_y < shooter_y[s] + shooter_height && player_y + player_height > shooter_y[s]) {
                    touched_enemy = true;
                }
            }
            for (int w = 0; w < lvl_warriors && !touched_enemy; ++w) {
                if (warrior_alive[w] && warrior_screen[w] == current_screen &&
                    player_x < warrior_x[w] + warrior_width && player_x + player_width > warrior_x[w] &&
                    player_y < warrior_y[w] + warrior_height && player_y + player_height > warrior_y[w]) {
                    touched_enemy = true;
                }
            }
            for (int fi = 0; fi < lvl_fish && !touched_enemy; ++fi) {
                if (fish_alive[fi] && fish_screen[fi] == current_screen &&
                    player_x < fish_x[fi] + fish_width && player_x + player_width > fish_x[fi] &&
                    player_y < fish_y[fi] + fish_height && player_y + player_height > fish_y[fi]) {
                    touched_enemy = true;
                }
            }

            if (touched_enemy) {
                int incoming_damage = 20;
                if (damage_reduction_timer > 0) {
                    incoming_damage = max(1, (incoming_damage * 25) / 100);
                }
                player_hp -= incoming_damage;
                player_invuln_timer = 55;
                play_hit_sound(hit_sound);
            }
        }

        if (player_hp <= 0) {
            if (player_lives > 0) player_lives--;
            player_hp = base_max_hp;
            player_x = respawn_x;
            float safe_floor = find_floor(level_data, piece_count, current_level, current_screen, respawn_x, respawn_x + player_width, 0.0f, playfield_bottom);
            if (safe_floor < 0.0f) safe_floor = (float)ground_y;
            player_y = safe_floor - player_height;
            velocity_y = 0.0f;
            on_ground = true;
            is_on_ladder = false;
        }

        // Grenades
        for (int g = 0; g < max_grenades; ++g) {
            if (!grenade_active[g]) continue;

            if (grenade_exploding[g]) {
                if (++grenade_blast_timer[g] >= grenade_blast_duration) {
                    grenade_active[g] = false;
                }
                continue;
            }

            bool hit_enemy = false;
            for (int c = 0; c < lvl_crawlers && !hit_enemy; ++c) {
                if (crawler_alive[c] && crawler_death_timer[c] == 0 && crawler_screen[c] == grenade_screen[g] &&
                    grenade_x[g] < crawler_x[c] + crawler_width && grenade_x[g] + grenade_w > crawler_x[c] &&
                    grenade_y[g] < crawler_y[c] + crawler_height && grenade_y[g] + grenade_h > crawler_y[c]) hit_enemy = true;
            }
            for (int b = 0; b < lvl_blue && !hit_enemy; ++b) {
                if (blue_alive[b] && blue_screen[b] == grenade_screen[g] &&
                    grenade_x[g] < blue_x[b] + blue_width && grenade_x[g] + grenade_w > blue_x[b] &&
                    grenade_y[g] < blue_y[b] + blue_height && grenade_y[g] + grenade_h > blue_y[b]) hit_enemy = true;
            }
            for (int f = 0; f < lvl_insects && !hit_enemy; ++f) {
                if (insect_alive[f] && insect_screen[f] == grenade_screen[g] &&
                    grenade_x[g] < insect_x[f] + insect_width && grenade_x[g] + grenade_w > insect_x[f] &&
                    grenade_y[g] < insect_y[f] + insect_height && grenade_y[g] + grenade_h > insect_y[f]) hit_enemy = true;
            }
            for (int l = 0; l < lvl_leopards && !hit_enemy; ++l) {
                if (leopard_alive[l] && leopard_screen[l] == grenade_screen[g] &&
                    grenade_x[g] < leopard_x[l] + leopard_width && grenade_x[g] + grenade_w > leopard_x[l] &&
                    grenade_y[g] < leopard_y[l] + leopard_height && grenade_y[g] + grenade_h > leopard_y[l]) hit_enemy = true;
            }
            for (int s = 0; s < lvl_shooters && !hit_enemy; ++s) {
                if (shooter_alive[s] && shooter_screen[s] == grenade_screen[g] &&
                    grenade_x[g] < shooter_x[s] + shooter_width && grenade_x[g] + grenade_w > shooter_x[s] &&
                    grenade_y[g] < shooter_y[s] + shooter_height && grenade_y[g] + grenade_h > shooter_y[s]) hit_enemy = true;
            }
            for (int w = 0; w < lvl_warriors && !hit_enemy; ++w) {
                if (warrior_alive[w] && warrior_screen[w] == grenade_screen[g] &&
                    grenade_x[g] < warrior_x[w] + warrior_width && grenade_x[g] + grenade_w > warrior_x[w] &&
                    grenade_y[g] < warrior_y[w] + warrior_height && grenade_y[g] + grenade_h > warrior_y[w]) hit_enemy = true;
            }
            for (int fi = 0; fi < lvl_fish && !hit_enemy; ++fi) {
                if (fish_alive[fi] && fish_screen[fi] == grenade_screen[g] &&
                    grenade_x[g] < fish_x[fi] + fish_width && grenade_x[g] + grenade_w > fish_x[fi] &&
                    grenade_y[g] < fish_y[fi] + fish_height && grenade_y[g] + grenade_h > fish_y[fi]) hit_enemy = true;
            }

            auto apply_lvl23_blast = [&]() {
                const float bx = grenade_x[g] + grenade_w * 0.5f;
                const float by = grenade_y[g] + grenade_h * 0.5f;
                const float r2 = grenade_blast_radius * grenade_blast_radius;
                for (int l = 0; l < lvl_leopards; ++l) {
                    if (!leopard_alive[l] || leopard_screen[l] != grenade_screen[g]) continue;
                    float dx = (leopard_x[l] + leopard_width * 0.5f) - bx, dy = (leopard_y[l] + leopard_height * 0.5f) - by;
                    if (dx * dx + dy * dy <= r2) {
                        leopard_hp[l] -= grenade_blast_damage;
                        if (leopard_hp[l] <= 0) {
                            leopard_alive[l] = false;
                            spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                                       leopard_x[l] + leopard_width * 0.5f, leopard_y[l] + leopard_height * 0.5f, leopard_screen[l]);
                        }
                    }
                }
                for (int s = 0; s < lvl_shooters; ++s) {
                    if (!shooter_alive[s] || shooter_screen[s] != grenade_screen[g]) continue;
                    float dx = (shooter_x[s] + shooter_width * 0.5f) - bx, dy = (shooter_y[s] + shooter_height * 0.5f) - by;
                    if (dx * dx + dy * dy <= r2) {
                        shooter_hp[s] -= grenade_blast_damage;
                        if (shooter_hp[s] <= 0) {
                            shooter_alive[s] = false;
                            spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                                       shooter_x[s] + shooter_width * 0.5f, shooter_y[s] + shooter_height * 0.5f, shooter_screen[s]);
                        }
                    }
                }
                for (int w = 0; w < lvl_warriors; ++w) {
                    if (!warrior_alive[w] || warrior_screen[w] != grenade_screen[g]) continue;
                    float dx = (warrior_x[w] + warrior_width * 0.5f) - bx, dy = (warrior_y[w] + warrior_height * 0.5f) - by;
                    if (dx * dx + dy * dy <= r2) {
                        warrior_hp[w] -= grenade_blast_damage;
                        if (warrior_hp[w] <= 0) {
                            warrior_alive[w] = false;
                            spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                                       warrior_x[w] + warrior_width * 0.5f, warrior_y[w] + warrior_height * 0.5f, warrior_screen[w]);
                        }
                    }
                }
                for (int fi = 0; fi < lvl_fish; ++fi) {
                    if (!fish_alive[fi] || fish_screen[fi] != grenade_screen[g]) continue;
                    float dx = (fish_x[fi] + fish_width * 0.5f) - bx, dy = (fish_y[fi] + fish_height * 0.5f) - by;
                    if (dx * dx + dy * dy <= r2) {
                        fish_hp[fi] -= grenade_blast_damage;
                        if (fish_hp[fi] <= 0) {
                            fish_alive[fi] = false;
                            spawn_refill(refill_x, refill_y, refill_vy, refill_screen, refill_pickup_delay, refill_active, refill_next_slot, max_refills,
                                         fish_x[fi] + fish_width * 0.5f, fish_y[fi] + fish_height * 0.5f, fish_screen[fi]);
                        }
                    }
                }
            };

            if (hit_enemy) {
                detonate_grenade(g, grenade_x, grenade_y, grenade_w, grenade_h,
                                 grenade_screen, grenade_exploding, grenade_blast_timer,
                                 grenade_blast_radius, grenade_blast_damage,
                                 crawler_x, crawler_y, crawler_screen, crawler_alive, crawler_hp, crawler_death_timer, lvl_crawlers, crawler_width, crawler_height,
                                 blue_x, blue_y, blue_screen, blue_alive, blue_hp, lvl_blue, blue_width, blue_height,
                                 insect_x, insect_y, insect_screen, insect_alive, insect_hp, lvl_insects, insect_width, insect_height,
                                 coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                                 grenade_explosion_sound);
                apply_lvl23_blast();
                continue;
            }

            if (!grenade_landed[g]) {
                grenade_air_timer[g]++;
                float old_bottom = grenade_y[g] + grenade_h;
                float next_x = grenade_x[g] + grenade_vx[g];

                if (check_solid_collision(level_data, piece_count, current_level, grenade_screen[g],
                                          next_x, next_x + grenade_w, grenade_y[g], grenade_y[g] + grenade_h)) {
                    grenade_vx[g] = -grenade_vx[g] * 0.35f;
                } else {
                    grenade_x[g] = next_x;
                }

                grenade_y[g] += grenade_vy[g];
                grenade_vy[g] += 0.36f;

                if (grenade_air_timer[g] >= 10) {
                    grenade_angle[g] += (grenade_vx[g] >= 0.0f ? 14.0f : -14.0f);
                }

                if (grenade_vy[g] >= 0.0f) {
                    float floor_y = find_floor(level_data, piece_count, current_level, grenade_screen[g],
                                               grenade_x[g], grenade_x[g] + grenade_w,
                                               old_bottom, grenade_y[g] + grenade_h);
                    if (floor_y >= 0.0f) {
                        grenade_y[g] = floor_y - grenade_h;
                        grenade_vx[g] = 0.0f;
                        grenade_vy[g] = 0.0f;
                        grenade_angle[g] = 0.0f;
                        grenade_landed[g] = true;
                        grenade_fuse[g] = 30;
                    }
                }

                if (grenade_y[g] > playfield_bottom) {
                    grenade_active[g] = false;
                    continue;
                }
            } else {
                grenade_fuse[g]--;
                if (grenade_fuse[g] <= 0) {
                    detonate_grenade(g, grenade_x, grenade_y, grenade_w, grenade_h,
                                     grenade_screen, grenade_exploding, grenade_blast_timer,
                                     grenade_blast_radius, grenade_blast_damage,
                                     crawler_x, crawler_y, crawler_screen, crawler_alive, crawler_hp, crawler_death_timer, lvl_crawlers, crawler_width, crawler_height,
                                     blue_x, blue_y, blue_screen, blue_alive, blue_hp, lvl_blue, blue_width, blue_height,
                                     insect_x, insect_y, insect_screen, insect_alive, insect_hp, lvl_insects, insect_width, insect_height,
                                     coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                                     grenade_explosion_sound);
                    apply_lvl23_blast();
                }
            }
        }

        update_refills(refill_x, refill_y, refill_vy, refill_screen, refill_pickup_delay, refill_active, max_refills, gravity * 0.55f, current_screen,
                       player_x, player_y, player_width, player_height, magnum_ammo, max_magnum_ammo, magnum_boost_timer, coin_sound, level_data, piece_count, current_level);
        update_coins(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, max_coins, gravity * 0.55f, current_screen, coin_radius, player_x, player_y, player_width, player_height, coin_sound, coins_collected, level_data, piece_count, current_level);

        update_level_powerups(clock_x, clock_y, clock_vy, clock_screen, clock_spawn_delay, clock_life_timer, clock_active, max_clocks, gravity * 0.55f, current_screen,
                              player_x, player_y, player_width, player_height, time_dilation_timer, player_hp, damage_reduction_timer, true, coin_sound, level_data, piece_count, current_level);
        update_level_powerups(chicken_x, chicken_y, chicken_vy, chicken_screen, chicken_spawn_delay, chicken_life_timer, chicken_active, max_chickens, gravity * 0.55f, current_screen,
                              player_x, player_y, player_width, player_height, time_dilation_timer, player_hp, damage_reduction_timer, false, coin_sound, level_data, piece_count, current_level);

        update_player_sprite(player_sprite, run_texture, stand_whip_texture, run_whip_texture, crouch_whip_texture, stand_shoot_texture,
                             ladder_climb_texture, ladder_whip_texture, crouch_throw_texture,
                             is_moving, on_ground, is_kneeling, is_whipping, whip_frame, is_shooting, shoot_frame,
                             is_grenade_throwing, grenade_throw_timer, grenade_throw_frame_delay,
                             is_on_ladder, velocity_y, ladder_step, ladder_timer,
                             run_step, anim_timer, anim_delay, frame_width, frame_height, foot_height);

        const bool draw_facing_right = facing_right || is_on_ladder;
        float scale_x = draw_facing_right ? player_scale : -player_scale;
        player_sprite.setScale(scale_x, player_scale);

        float visual_width = frame_width * player_scale;
        float draw_x = draw_facing_right
            ? player_x + (player_width - visual_width) / 2.0f
            : player_x + (player_width + visual_width) / 2.0f;

        float draw_y = player_y + player_height - foot_height * player_scale;
        player_sprite.setPosition(draw_x, draw_y);
        if (player_invuln_timer > 0 && (player_invuln_timer / 5) % 2 == 0)
            player_sprite.setColor(Color(255, 255, 255, 110));
        else
            player_sprite.setColor(Color::White);

        if (level_cleared_timer > 0) {
            level_cleared_timer--;
            if (level_cleared_timer == 0) {
                level_time_frames = level_time_seconds * 60;
            }
        }

        // ---- Bottom HUD bookkeeping: timer & exact Page 12 scoring ----
        if (level_time_frames > 0 && level_cleared_timer <= 0) level_time_frames--;

        for (int c = 0; c < lvl_crawlers; ++c) {
            if (prev_crawler_hp[c] > 0 && crawler_hp[c] <= 0) score += score_per_crawler;
            prev_crawler_hp[c] = crawler_hp[c];
        }
        for (int b = 0; b < lvl_blue; ++b) {
            if (prev_blue_hp[b] > 0 && blue_hp[b] <= 0) score += score_per_blue;
            prev_blue_hp[b] = blue_hp[b];
        }
        for (int f = 0; f < lvl_insects; ++f) {
            if (prev_insect_hp[f] > 0 && insect_hp[f] <= 0) score += score_per_insect;
            prev_insect_hp[f] = insect_hp[f];
        }
        for (int l = 0; l < lvl_leopards; ++l) {
            if (prev_leopard_hp[l] > 0 && leopard_hp[l] <= 0) score += score_per_leopard;
            prev_leopard_hp[l] = leopard_hp[l];
        }
        for (int s = 0; s < lvl_shooters; ++s) {
            if (prev_shooter_hp[s] > 0 && shooter_hp[s] <= 0) score += score_per_shooter;
            prev_shooter_hp[s] = shooter_hp[s];
        }
        for (int w = 0; w < lvl_warriors; ++w) {
            if (prev_warrior_hp[w] > 0 && warrior_hp[w] <= 0) score += score_per_warrior;
            prev_warrior_hp[w] = warrior_hp[w];
        }
        for (int fi = 0; fi < lvl_fish; ++fi) {
            if (prev_fish_hp[fi] > 0 && fish_hp[fi] <= 0) score += score_per_fish;
            prev_fish_hp[fi] = fish_hp[fi];
        }
        if (coins_collected > prev_coins_collected) {
            score += (coins_collected - prev_coins_collected) * score_per_coin;
            prev_coins_collected = coins_collected;
        }

        if (is_whipping) selected_weapon = 0;
        else if (is_shooting) selected_weapon = 1;
        else if (is_grenade_throwing) selected_weapon = 2;

        window.clear();
        display_background(window, bg_sprite, dark_rec_sprite);
        draw_level(window, level_sprite, block_texture, ladder_texture, level_data, piece_count, current_level, current_screen);

        // Display all active enemies & shared fireballs
        display_crawlers(window, crawler_sprite, crawler_texture, crawler_x, crawler_y, crawler_screen, crawler_alive, crawler_death_timer, lvl_crawlers, crawler_width, current_screen, crawler_scale);
        display_blue_enemies(window, blue_sprite, blue_stand_texture, blue_jump_texture, blue_x, blue_y, blue_screen, blue_alive, blue_on_ground, lvl_blue, blue_width, current_screen, blue_scale);
        display_flying_insects(window, insect_sprite, insect_texture, insect_x, insect_y, insect_screen, insect_alive, lvl_insects, insect_width, current_screen, insect_scale);
        display_leopards(window, leopard_sprite, leopard_texture, leopard_x, leopard_y, leopard_screen, leopard_frame, leopard_alive, lvl_leopards, leopard_frame_w, leopard_frame_h, current_screen, leopard_scale);
        display_green_shooters(window, green_shooter_sprite, green_shooter_texture, shooter_x, shooter_y, shooter_screen, shooter_frame, shooter_alive, lvl_shooters, shooter_frame_w, shooter_frame_h, current_screen, shooter_scale);
        display_tribal_warriors(window, tribal_warrior_sprite, tribal_warrior_texture, warrior_x, warrior_y, warrior_screen, warrior_frame, warrior_alive, lvl_warriors, warrior_frame_w, warrior_frame_h, current_screen, warrior_scale);
        display_leaping_fish(window, leaping_fish_sprite, leaping_fish_texture, fish_x, fish_y, fish_vy, fish_screen, fish_alive, lvl_fish, fish_frame_w, fish_frame_h, current_screen, fish_scale);
        display_fireballs(window, fireball_sprite, fireball_texture, fireball_x, fireball_y, fireball_screen, fireball_frame, fireball_active, max_fireballs, fb_frame_w, fb_frame_h, current_screen, fb_scale);

        display_coins(window, coin_sprite, coin_texture, coin_x, coin_y, coin_screen, coin_frame, coin_active, max_coins, current_screen, coin_frame_w, coin_frame_h, coin_scale);
        display_refills(window, refill_sprite, refill_texture, refill_x, refill_y, refill_screen, refill_active, max_refills, current_screen);
        display_level_powerups(window, clock_sprite, clock_texture, clock_x, clock_y, clock_screen, clock_active, max_clocks, current_screen, 40.0f);
        display_level_powerups(window, chicken_sprite, chicken_texture, chicken_x, chicken_y, chicken_screen, chicken_active, max_chickens, current_screen, 40.0f);

        // Draw grenades & explosions
        const unsigned int g_tex_width = grenade_texture.getSize().x;
        const unsigned int g_tex_height = grenade_texture.getSize().y;
        const int g_frame_w = (g_tex_width >= 3) ? (int)(g_tex_width / 3) : 16;
        const int g_frame_h = (g_tex_height > 0) ? (int)g_tex_height : 16;
        const float g_scale = 2.0f;

        const unsigned int exp_tex_width = explosion_texture.getSize().x;
        const unsigned int exp_tex_height = explosion_texture.getSize().y;
        const int exp_frames = (exp_tex_height > 0 && exp_tex_width >= exp_tex_height) ? max(1, (int)(exp_tex_width / exp_tex_height)) : 1;
        const int exp_frame_w = (exp_tex_width > 0) ? (int)(exp_tex_width / exp_frames) : 32;
        const int exp_frame_h = (exp_tex_height > 0) ? (int)exp_tex_height : 32;

        for (int g = 0; g < max_grenades; ++g) {
            if (!grenade_active[g] || grenade_screen[g] != current_screen) continue;
            if (grenade_exploding[g]) {
                int exp_frame = min(exp_frames - 1, (grenade_blast_timer[g] * exp_frames) / grenade_blast_duration);
                float progress = (float)grenade_blast_timer[g] / (float)grenade_blast_duration;
                float exp_scale = 3.0f + 1.0f * sin(progress * 3.14159f);
                explosion_sprite.setTexture(explosion_texture, false);
                explosion_sprite.setTextureRect(IntRect(exp_frame * exp_frame_w, 0, exp_frame_w, exp_frame_h));
                explosion_sprite.setOrigin(exp_frame_w * 0.5f, exp_frame_h * 0.5f);
                explosion_sprite.setScale(exp_scale, exp_scale);
                explosion_sprite.setPosition(grenade_x[g] + grenade_w * 0.5f, grenade_y[g] + grenade_h * 0.5f);
                window.draw(explosion_sprite);
            } else {
                int g_stage = 0;
                if (grenade_landed[g]) g_stage = 2;
                else if (grenade_air_timer[g] >= 10) g_stage = 1;

                grenade_sprite.setTexture(grenade_texture, false);
                grenade_sprite.setTextureRect(IntRect(g_stage * g_frame_w, 0, g_frame_w, g_frame_h));
                grenade_sprite.setOrigin(g_frame_w * 0.5f, g_frame_h * 0.5f);
                grenade_sprite.setScale(g_scale, g_scale);
                grenade_sprite.setRotation(g_stage == 1 ? grenade_angle[g] : 0.0f);
                grenade_sprite.setPosition(grenade_x[g] + grenade_w * 0.5f, grenade_y[g] + grenade_h * 0.5f);
                window.draw(grenade_sprite);
            }
        }

        display_magnum_bullets(window, bullet_x, bullet_y, bullet_screen, bullet_active, max_bullets, current_screen, bullet_width, bullet_height);
        window.draw(player_sprite);

        if (screen_transition_timer > 0) {
            RectangleShape screen_flash(Vector2f((float)screen_x, (float)playfield_bottom));
            screen_flash.setPosition(0.0f, 0.0f);
            int flash_alpha = (screen_transition_timer * 110) / screen_transition_duration;
            screen_flash.setFillColor(Color(0, 0, 0, (unsigned char)flash_alpha));
            window.draw(screen_flash);
        }
        if (level_cleared_timer > 0) {
            display_level_cleared(window, hud_font, hud_font_loaded, score, (level_time_frames + 59) / 60, playfield_bottom);
        }

        window.draw(dark_rec_sprite);
        display_hud(window, hud_font, hud_font_loaded, hud_sprite,
                    hud_weapon_texture, hud_bullet_texture, grenade_texture, coin_texture,
                    coin_frame_w, coin_frame_h,
                    current_level, score, (level_time_frames + 59) / 60, player_lives, coins_collected,
                    magnum_ammo, grenades_left, selected_weapon, player_hp, base_max_hp,
                    -1.0f, hud_top);

        window.display();
    }

    grenade_explosion_sound.stop();
    coin_sound.stop();
    magnum_sound.stop();
    whip_sound.stop();
    hit_sound.stop();
    level_music.stop();
    return 0;
}

void detonate_grenade(int g, float grenade_x[], float grenade_y[], float grenade_w, float grenade_h,
                      int grenade_screen[], bool grenade_exploding[], int grenade_blast_timer[],
                      const float blast_radius, const int blast_damage,
                      float crawler_x[], float crawler_y[], int crawler_screen[], bool crawler_alive[], int crawler_hp[], int crawler_death_timer[], const int max_crawlers, int crawler_width, int crawler_height,
                      float blue_x[], float blue_y[], int blue_screen[], bool blue_alive[], int blue_hp[], const int max_blue_enemies, int blue_width, int blue_height,
                      float insect_x[], float insect_y[], int insect_screen[], bool insect_alive[], int insect_hp[], const int max_insects, int insect_width, int insect_height,
                      float coin_x[], float coin_y[], float coin_vy[], int coin_screen[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], bool coin_active[], int& coin_next_slot, const int max_coins,
                      Sound& grenade_explosion_sound) {
    grenade_exploding[g] = true;
    grenade_blast_timer[g] = 0;
    grenade_explosion_sound.play();

    const float blast_x = grenade_x[g] + grenade_w * 0.5f;
    const float blast_y = grenade_y[g] + grenade_h * 0.5f;
    const float radius_sq = blast_radius * blast_radius;

    for (int c = 0; c < max_crawlers; ++c) {
        if (!crawler_alive[c] || crawler_death_timer[c] > 0 || crawler_screen[c] != grenade_screen[g]) continue;
        float dx = (crawler_x[c] + crawler_width * 0.5f) - blast_x;
        float dy = (crawler_y[c] + crawler_height * 0.5f) - blast_y;
        if (dx * dx + dy * dy <= radius_sq) {
            crawler_hp[c] -= blast_damage;
            if (crawler_hp[c] <= 0) {
                crawler_hp[c] = 0;
                crawler_death_timer[c] = 6; // Delay before crawler disappears and drops its refill reward
            }
        }
    }

    for (int b = 0; b < max_blue_enemies; ++b) {
        if (!blue_alive[b] || blue_screen[b] != grenade_screen[g]) continue;
        float dx = (blue_x[b] + blue_width * 0.5f) - blast_x;
        float dy = (blue_y[b] + blue_height * 0.5f) - blast_y;
        if (dx * dx + dy * dy <= radius_sq) {
            blue_hp[b] -= blast_damage;
            if (blue_hp[b] <= 0) {
                blue_alive[b] = false;
                spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay,
                           coin_active, coin_next_slot, max_coins,
                           blue_x[b] + blue_width * 0.5f, blue_y[b] + blue_height * 0.5f, blue_screen[b]);
            }
        }
    }

    for (int f = 0; f < max_insects; ++f) {
        if (!insect_alive[f] || insect_screen[f] != grenade_screen[g]) continue;
        float dx = (insect_x[f] + insect_width * 0.5f) - blast_x;
        float dy = (insect_y[f] + insect_height * 0.5f) - blast_y;
        if (dx * dx + dy * dy <= radius_sq) {
            insect_hp[f] -= blast_damage;
            if (insect_hp[f] <= 0) {
                insect_alive[f] = false;
                spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay,
                           coin_active, coin_next_slot, max_coins,
                           insect_x[f] + insect_width * 0.5f, insect_y[f] + insect_height * 0.5f, insect_screen[f]);
            }
        }
    }
}

void display_background(RenderWindow& window, Sprite& bg_sprite, Sprite& dark_rec_sprite) {
    window.draw(bg_sprite);
    window.draw(dark_rec_sprite);
}

void draw_level(RenderWindow& window, Sprite& sprite,
                Texture& block_texture,
                Texture& ladder_texture,
                float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level, int current_screen) {
    const int l = current_level - 1;
    const int s = current_screen - 1;
    // Draw order: floor/platform blocks first, then the ladder.
    const int draw_order[3] = { 1, 4, 6 };

    for (int order = 0; order < 3; ++order) {
        const int wanted = draw_order[order];
        for (int i = 0; i < piece_count[l][s]; ++i) {
            const int type = (int)level_data[l][s][i][0];
            if (type != wanted) continue;

            const float x = level_data[l][s][i][1] * TILE;
            const float y = level_data[l][s][i][2] * TILE;
            const float w = level_data[l][s][i][3] * TILE;
            const float h = level_data[l][s][i][4] * TILE;

            if (type == 1 || type == 4) {
                const unsigned int block_tex_width = block_texture.getSize().x;
                const unsigned int block_tex_height = block_texture.getSize().y;
                const float scale = min(1.05f, h / (float)block_tex_height);
                const float tile_w = block_tex_width * scale;
                const float tile_h = block_tex_height * scale;

                sprite.setTexture(block_texture, true);
                sprite.setColor(Color::White);

                for (float dy = 0.0f; dy < h - 0.01f; dy += tile_h) {
                    int source_h = (int)ceil((h - dy) / scale);
                    if (source_h > (int)block_tex_height) source_h = (int)block_tex_height;
                    if (source_h < 1) source_h = 1;
                    for (float dx = 0.0f; dx < w - 0.01f; dx += tile_w) {
                        int source_w = (int)ceil((w - dx) / scale);
                        if (source_w > (int)block_tex_width) source_w = (int)block_tex_width;
                        if (source_w < 1) source_w = 1;
                        sprite.setTextureRect(IntRect(0, 0, source_w, source_h));
                        sprite.setScale(scale, scale);
                        sprite.setPosition(x + dx, y + dy);
                        window.draw(sprite);
                    }
                }
            }
            else if (type == 6) {
                const unsigned int ladder_tex_width = ladder_texture.getSize().x;
                const unsigned int ladder_tex_height = ladder_texture.getSize().y;
                const float scale = w / (float)ladder_tex_width;
                const int source_h = max(1, (int)ceil(h / scale));

                sprite.setTexture(ladder_texture, true);
                sprite.setTextureRect(IntRect(0, 0, (int)ladder_tex_width, source_h));
                sprite.setScale(scale, scale);
                sprite.setColor(Color::White);
                sprite.setPosition(x, y);
                window.draw(sprite);
            }
        }
    }
}

// Solid collision against the block1 floor/platform pieces (1/4)
bool check_solid_collision(float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int level, int screen, float left, float right, float top, float bottom) {
    int l = level - 1;
    int s = screen - 1;
    for (int i = 0; i < piece_count[l][s]; i++) {
        int type = (int)level_data[l][s][i][0];
        if (type != 1 && type != 4) {
            continue;
        }

        float ox0 = level_data[l][s][i][1] * TILE;
        float oy0 = level_data[l][s][i][2] * TILE;
        float ox1 = ox0 + level_data[l][s][i][3] * TILE;
        float oy1 = oy0 + level_data[l][s][i][4] * TILE;

        if (bottom <= oy0 + 4.0f) {
            continue;
        }

        if (right > ox0 && left < ox1 && bottom > oy0 + 2.0f && top < oy1) {
            return true;
        }
    }
    return false;
}

float find_floor(float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int level, int screen, float left, float right, float old_bottom, float new_bottom) {
    int l = level - 1;
    int s = screen - 1;
    float best = -1.0f;

    for (int i = 0; i < piece_count[l][s]; i++) {
        int type = (int)level_data[l][s][i][0];
        if (type != 1 && type != 4) {
            continue;
        }

        float x0 = level_data[l][s][i][1] * TILE;
        float x1 = x0 + level_data[l][s][i][3] * TILE;
        float top = level_data[l][s][i][2] * TILE;

        bool over_it = (right > x0 + 2.0f && left < x1 - 2.0f);
        if (over_it && old_bottom <= top + 20.0f && new_bottom >= top) {
            if (best < 0.0f || top < best) {
                best = top;
            }
        }
    }
    return best;
}

float find_ceiling(float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int level, int screen, float left, float right, float old_top, float new_top) {
    int l = level - 1;
    int s = screen - 1;
    float best = -1.0f;

    for (int i = 0; i < piece_count[l][s]; i++) {
        int type = (int)level_data[l][s][i][0];
        if (type != 1 && type != 4) {
            continue;
        }

        float x0 = level_data[l][s][i][1] * TILE;
        float x1 = x0 + level_data[l][s][i][3] * TILE;
        float bottom = (level_data[l][s][i][2] + level_data[l][s][i][4]) * TILE;

        bool under_it = (right > x0 + 4.0f && left < x1 - 4.0f);
        if (under_it && old_top >= bottom - 12.0f && new_top <= bottom) {
            if (best < 0.0f || bottom > best) {
                best = bottom;
            }
        }
    }
    return best;
}

bool find_ladder(float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int level, int screen, float x, float& top_y, float& bottom_y, float& middle_x) {
    int l = level - 1;
    int s = screen - 1;

    for (int i = 0; i < piece_count[l][s]; i++) {
        if ((int)level_data[l][s][i][0] != 6) {
            continue;
        }

        float x0 = level_data[l][s][i][1] * TILE;
        float x1 = x0 + level_data[l][s][i][3] * TILE;
        if (x >= x0 - 8.0f && x <= x1 + 8.0f) {
            top_y = level_data[l][s][i][2] * TILE;
            bottom_y = top_y + level_data[l][s][i][4] * TILE;
            middle_x = (x0 + x1) / 2.0f;
            return true;
        }
    }
    return false;
}

// Spawn strictly on Quinn's right (where Quinn is yet to go), never on Quinn's left.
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
    hit_sound.play();
}

void player_kneel(float& player_y, int& player_height, const int stand_height, const int kneel_height, bool& is_kneeling, bool on_ground, bool is_grenade_throwing, float player_x, int player_width, int current_level, int current_screen, bool is_on_ladder, float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS]) {
    bool kneel_pressed = Keyboard::isKeyPressed(Keyboard::Down) || is_grenade_throwing;

    float ladder_top = 0.0f, ladder_bottom = 0.0f, ladder_middle = 0.0f;
    if (!is_grenade_throwing && find_ladder(level_data, piece_count, current_level, current_screen, player_x + player_width / 2.0f, ladder_top, ladder_bottom, ladder_middle)) {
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
        if (standing_y >= 0.0f && !check_solid_collision(level_data, piece_count, current_level, current_screen, player_x, player_x + player_width, standing_y, player_y + player_height)) {
            player_y = standing_y;
            player_height = stand_height;
            is_kneeling = false;
        }
    }
}

void player_movement(float& player_x, float& player_y, const int player_height, float& velocity_y, bool& on_ground, bool is_kneeling, bool& facing_right, bool& is_moving, bool& was_against_wall, bool& jump_key_released, Sound& hit_sound, const float walk_speed, const float jump_velocity, const int player_width, int& current_screen, const int max_screens, int& current_level, const int max_levels, bool& is_on_ladder, float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS]) {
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
    bool near_ladder = find_ladder(level_data, piece_count, current_level, current_screen, player_x + player_width / 2.0f, ladder_top, ladder_bottom, ladder_middle);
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
            velocity_y = 0.0f;
            on_ground = false;
        }
    }

    if (is_on_ladder) {
        // Glide onto the ladder's centre line (max 5 px per frame) instead of jumping there in one frame
        float target_x = ladder_middle - player_width / 2.0f;
        if (player_x < target_x) {
            player_x += 5.0f;
            if (player_x > target_x) player_x = target_x;
        } else if (player_x > target_x) {
            player_x -= 5.0f;
            if (player_x < target_x) player_x = target_x;
        }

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
            if (!check_solid_collision(level_data, piece_count, current_level, current_screen, candidate_x, candidate_x + player_width, player_y, player_y + player_height)) {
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
        } else if (current_level < max_levels) {
            current_level++;
            current_screen = 1;
            player_x = 20.0f;
        } else {
            current_level = 1;
            current_screen = 1;
            player_x = 20.0f;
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

void player_gravity(float& player_y, float& velocity_y, bool& on_ground, Sound& hit_sound, const float gravity, const float terminal_velocity, const int player_height, float player_x, int player_width, int current_level, int current_screen, bool& is_on_ladder, float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS]) {
    if (is_on_ladder) {
        player_y += velocity_y;
        return;
    }

    bool was_on_ground = on_ground;
    float next_y = player_y + velocity_y;

    if (velocity_y < 0.0f) {
        float ceiling_bottom = find_ceiling(level_data, piece_count, current_level, current_screen, player_x, player_x + player_width, player_y, next_y);
        if (ceiling_bottom >= 0.0f) {
            player_y = ceiling_bottom;
            velocity_y = 0.0f;
        } else {
            player_y = next_y;
            on_ground = false;
            velocity_y += gravity;
        }
    } else {
        float landing_top = find_floor(level_data, piece_count, current_level, current_screen, player_x, player_x + player_width, player_y + player_height, next_y + player_height);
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

void update_player_whip(bool& is_whipping, bool is_shooting, bool& was_q_pressed, int& whip_frame, int& whip_timer, const int whip_delay, Sound& whip_sound) {
    bool q_pressed = Keyboard::isKeyPressed(Keyboard::Q);

    if (q_pressed && !was_q_pressed && !is_whipping && !is_shooting) {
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

void update_player_shoot(bool& is_shooting, bool is_whipping, bool is_on_ladder,
                         bool& was_e_pressed, bool& bullet_spawned_this_shot,
                         int& shoot_frame, int& shoot_timer, const int shoot_delay,
                         int& magnum_ammo, Sound& magnum_sound) {
    bool e_pressed = Keyboard::isKeyPressed(Keyboard::E);

    if (e_pressed && !was_e_pressed && !is_shooting && !is_whipping && !is_on_ladder && magnum_ammo > 0) {
        is_shooting = true;
        bullet_spawned_this_shot = false;
        shoot_frame = 0;
        shoot_timer = 0;
        magnum_ammo--;
    }
    was_e_pressed = e_pressed;

    if (is_shooting) {
        shoot_timer++;
        if (shoot_timer >= shoot_delay) {
            shoot_timer = 0;
            shoot_frame++;
            if (shoot_frame >= 3) {
                is_shooting = false;
                shoot_frame = 0;
            }
        }
    }
}

void update_player_sprite(Sprite& player_sprite, Texture& run_texture, Texture& stand_whip_texture, Texture& run_whip_texture, Texture& crouch_whip_texture, Texture& stand_shoot_texture,
                          Texture& ladder_climb_texture, Texture& ladder_whip_texture, Texture& crouch_throw_texture,
                          bool is_moving, bool on_ground, bool is_kneeling, bool is_whipping, int whip_frame, bool is_shooting, int shoot_frame,
                          bool is_grenade_throwing, int grenade_throw_timer, int grenade_throw_frame_delay,
                          bool is_on_ladder, float velocity_y, int& ladder_step, int& ladder_timer,
                          int& run_step, int& anim_timer, const int anim_delay, int& frame_width, int& frame_height, int& foot_height) {
    // Start every new climb from the neutral pose
    if (!is_on_ladder) {
        ladder_step = 2;
        ladder_timer = 0;
    }

    // Crouch-and-throw grenade animation: 4 frames sliced cleanly via IntRect
    if (is_grenade_throwing) {
        const int throw_frames = 4;
        const unsigned int throw_tex_width = crouch_throw_texture.getSize().x;
        const unsigned int throw_tex_height = crouch_throw_texture.getSize().y;
        frame_width = (throw_tex_width >= 4) ? (int)(throw_tex_width / throw_frames) : 49;
        frame_height = (throw_tex_height > 0) ? (int)throw_tex_height : 48;
        foot_height = frame_height - 4;

        int throw_frame = min(throw_frames - 1, grenade_throw_timer / grenade_throw_frame_delay);
        player_sprite.setTexture(crouch_throw_texture, true);
        player_sprite.setTextureRect(IntRect(throw_frame * frame_width, 0, frame_width, frame_height));
        return;
    }

    // Whipping on a ladder: ready pose, three whip frames, final stretch (50x47 cells)
    if (is_on_ladder && is_whipping) {
        frame_width = 50;
        frame_height = 47;
        foot_height = 45;
        player_sprite.setTexture(ladder_whip_texture);
        player_sprite.setTextureRect(IntRect(whip_frame * frame_width, 0, frame_width, frame_height));
        return;
    }

    // Climbing: the frames only advance while Quinn is actually moving up or down
    if (is_on_ladder) {
        const int climb_cycle[4] = { 0, 1, 2, 1 };
        const int climb_delay = 8;
        frame_width = 28;
        frame_height = 47;
        foot_height = 45;

        if (velocity_y != 0.0f) {
            ladder_timer++;
            if (ladder_timer >= climb_delay) {
                ladder_timer = 0;
                ladder_step = (ladder_step + 1) % 4;
            }
        }

        player_sprite.setTexture(ladder_climb_texture);
        player_sprite.setTextureRect(IntRect(climb_cycle[ladder_step] * frame_width, 0, frame_width, frame_height));
        return;
    }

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

    if (is_shooting) {
        frame_width = 59;
        frame_height = 48;
        foot_height = 44;
        player_sprite.setTexture(stand_shoot_texture);
        player_sprite.setTextureRect(IntRect(shoot_frame * frame_width, 0, frame_width, frame_height));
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

void update_whip_hitbox(bool is_whipping, bool is_kneeling, bool on_ground, bool facing_right, int whip_frame, float player_x, float player_y, int player_width, int player_height, bool& whip_hitbox_active, float& whip_box_x, float& whip_box_y, float& whip_box_w, float& whip_box_h, bool is_on_ladder) {
    if (!is_whipping || (whip_frame != 3 && whip_frame != 4)) {
        whip_hitbox_active = false;
        whip_box_w = 0.0f;
        whip_box_h = 0.0f;
        return;
    }

    // Whip on a ladder: 50x47 cells, feet on row 45, legs centred, sprite never mirrored
    if (is_on_ladder) {
        const float ladder_scale = 2.65f;
        const float ladder_visual_width = 50.0f * ladder_scale;
        const float ladder_top_y = player_y + player_height - 45.0f * ladder_scale;
        int lx, ly, lw, lh;
        if (whip_frame == 3) { lx = 25; ly = 2;  lw = 18; lh = 22; }   // arc in front of / above Quinn
        else                 { lx = 33; ly = 27; lw = 15; lh = 14; }   // final stretch, lower right

        whip_hitbox_active = true;
        whip_box_w = lw * ladder_scale;
        whip_box_h = lh * ladder_scale;
        whip_box_y = ladder_top_y + ly * ladder_scale;
        whip_box_x = player_x + (player_width - ladder_visual_width) / 2.0f + lx * ladder_scale;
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
                     float crawler_x[], float crawler_y[], int crawler_screen[], bool crawler_alive[], int crawler_hp[], int crawler_death_timer[], const int max_crawlers, int crawler_width, int crawler_height,
                     float blue_x[], float blue_y[], int blue_screen[], bool blue_alive[], int blue_hp[], const int max_blue_enemies, int blue_width, int blue_height,
                     float insect_x[], float insect_y[], int insect_screen[], bool insect_alive[], int insect_hp[], const int max_insects, int insect_width, int insect_height,
                     float coin_x[], float coin_y[], float coin_vy[], int coin_screen[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], bool coin_active[], int& coin_next_slot, const int max_coins,
                     Sound& hit_sound) {
    if (!whip_hitbox_active) return;

    for (int i = 0; i < max_crawlers; i++) {
        if (!crawler_alive[i] || crawler_death_timer[i] > 0 || crawler_screen[i] != current_screen) continue;
        if (whip_box_x < crawler_x[i] + crawler_width &&
            whip_box_x + whip_box_w > crawler_x[i] &&
            whip_box_y < crawler_y[i] + crawler_height &&
            whip_box_y + whip_box_h > crawler_y[i]) {
            crawler_hp[i] = 0;
            crawler_death_timer[i] = 6; // Hit-stun death delay before disappearing & dropping refill
            play_hit_sound(hit_sound);
        }
    }

    for (int i = 0; i < max_blue_enemies; i++) {
        if (!blue_alive[i] || blue_screen[i] != current_screen) continue;
        if (whip_box_x < blue_x[i] + blue_width &&
            whip_box_x + whip_box_w > blue_x[i] &&
            whip_box_y < blue_y[i] + blue_height &&
            whip_box_y + whip_box_h > blue_y[i]) {
            blue_hp[i] = 0;
            blue_alive[i] = false;
            spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                       blue_x[i] + blue_width * 0.5f, blue_y[i] + blue_height * 0.5f, blue_screen[i]);
            play_hit_sound(hit_sound);
        }
    }

    for (int i = 0; i < max_insects; i++) {
        if (!insect_alive[i] || insect_screen[i] != current_screen) continue;
        if (whip_box_x < insect_x[i] + insect_width &&
            whip_box_x + whip_box_w > insect_x[i] &&
            whip_box_y < insect_y[i] + insect_height &&
            whip_box_y + whip_box_h > insect_y[i]) {
            insect_hp[i] = 0;
            insect_alive[i] = false;
            spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                       insect_x[i] + insect_width * 0.5f, insect_y[i] + insect_height * 0.5f, insect_screen[i]);
            play_hit_sound(hit_sound);
        }
    }
}

void init_bullets(bool bullet_active[], const int max_bullets) {
    for (int i = 0; i < max_bullets; i++) {
        bullet_active[i] = false;
    }
}

void spawn_magnum_bullet(float bullet_x[], float bullet_y[], float bullet_vx[],
                         int bullet_screen[], bool bullet_active[], const int max_bullets,
                         float player_x, float player_y, int player_width, int player_height,
                         bool facing_right, int current_screen, const float bullet_speed) {
    for (int i = 0; i < max_bullets; i++) {
        if (!bullet_active[i]) {
            bullet_active[i] = true;
            bullet_screen[i] = current_screen;
            bullet_x[i] = facing_right ? (player_x + player_width + 28.0f) : (player_x - 42.0f);
            bullet_y[i] = player_y + player_height - 79.0f;
            bullet_vx[i] = facing_right ? bullet_speed : -bullet_speed;
            break;
        }
    }
}

void update_magnum_bullets(float bullet_x[], float bullet_y[], float bullet_vx[],
                           int bullet_screen[], bool bullet_active[], const int max_bullets,
                           const float bullet_w, const float bullet_h, const int magnum_damage, const float time_scale,
                           float crawler_x[], float crawler_y[], int crawler_screen[], bool crawler_alive[], int crawler_hp[], int crawler_death_timer[], const int max_crawlers, int crawler_w, int crawler_h,
                           float blue_x[], float blue_y[], int blue_screen[], bool blue_alive[], int blue_hp[], const int max_blue, int blue_w, int blue_h,
                           float insect_x[], float insect_y[], int insect_screen[], bool insect_alive[], int insect_hp[], const int max_insects, int insect_w, int insect_h,
                           float coin_x[], float coin_y[], float coin_vy[], int coin_screen[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], bool coin_active[], int& coin_next_slot, const int max_coins,
                           float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level, Sound& hit_sound) {
    for (int i = 0; i < max_bullets; i++) {
        if (!bullet_active[i]) continue;

        bullet_x[i] += bullet_vx[i] * time_scale;

        if (bullet_x[i] < 0.0f || bullet_x[i] > screen_x ||
            check_solid_collision(level_data, piece_count, current_level, bullet_screen[i],
                                  bullet_x[i], bullet_x[i] + bullet_w,
                                  bullet_y[i], bullet_y[i] + bullet_h)) {
            bullet_active[i] = false;
            continue;
        }

        // 1. Hit Spiked Crawlers (10 HP base damage, 20 HP when boosted)
        for (int c = 0; c < max_crawlers; c++) {
            if (!crawler_alive[c] || crawler_death_timer[c] > 0 || crawler_screen[c] != bullet_screen[i]) continue;
            if (bullet_x[i] < crawler_x[c] + crawler_w && bullet_x[i] + bullet_w > crawler_x[c] &&
                bullet_y[i] < crawler_y[c] + crawler_h && bullet_y[i] + bullet_h > crawler_y[c]) {
                bullet_active[i] = false;
                crawler_hp[c] -= magnum_damage;
                if (crawler_hp[c] <= 0) {
                    crawler_hp[c] = 0;
                    crawler_death_timer[c] = 6; // Delay before crawler disappears and drops refill
                }
                play_hit_sound(hit_sound);
                break;
            }
        }
        if (!bullet_active[i]) continue;

        // 2. Hit Blue Jumping Enemies
        for (int b = 0; b < max_blue; b++) {
            if (!blue_alive[b] || blue_screen[b] != bullet_screen[i]) continue;
            if (bullet_x[i] < blue_x[b] + blue_w && bullet_x[i] + bullet_w > blue_x[b] &&
                bullet_y[i] < blue_y[b] + blue_h && bullet_y[i] + bullet_h > blue_y[b]) {
                bullet_active[i] = false;
                blue_hp[b] -= magnum_damage;
                if (blue_hp[b] <= 0) {
                    blue_alive[b] = false;
                    spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay,
                               coin_active, coin_next_slot, max_coins,
                               blue_x[b] + blue_w * 0.5f, blue_y[b] + blue_h * 0.5f, blue_screen[b]);
                }
                play_hit_sound(hit_sound);
                break;
            }
        }
        if (!bullet_active[i]) continue;

        // 3. Hit Flying Insects
        for (int f = 0; f < max_insects; f++) {
            if (!insect_alive[f] || insect_screen[f] != bullet_screen[i]) continue;
            if (bullet_x[i] < insect_x[f] + insect_w && bullet_x[i] + bullet_w > insect_x[f] &&
                bullet_y[i] < insect_y[f] + insect_h && bullet_y[i] + bullet_h > insect_y[f]) {
                bullet_active[i] = false;
                insect_hp[f] -= magnum_damage;
                if (insect_hp[f] <= 0) {
                    insect_alive[f] = false;
                    spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay,
                               coin_active, coin_next_slot, max_coins,
                               insect_x[f] + insect_w * 0.5f, insect_y[f] + insect_h * 0.5f, insect_screen[f]);
                }
                play_hit_sound(hit_sound);
                break;
            }
        }
    }
}

void display_magnum_bullets(RenderWindow& window, float bullet_x[], float bullet_y[],
                            int bullet_screen[], bool bullet_active[], const int max_bullets,
                            int current_screen, float bullet_w, float bullet_h) {
    RectangleShape bullet_rect(Vector2f(bullet_w, bullet_h));
    bullet_rect.setFillColor(Color(255, 230, 90));
    for (int i = 0; i < max_bullets; i++) {
        if (!bullet_active[i] || bullet_screen[i] != current_screen) continue;
        bullet_rect.setPosition(bullet_x[i], bullet_y[i]);
        window.draw(bullet_rect);
    }
}

void init_crawlers(bool crawler_alive[], int crawler_hp[], int crawler_death_timer[], const int max_crawlers, const int crawler_max_hp) {
    for (int i = 0; i < max_crawlers; i++) {
        crawler_alive[i] = false;
        crawler_hp[i] = crawler_max_hp;
        crawler_death_timer[i] = 0;
    }
}

void spawn_next_crawler(int& spawned_count, int& spawn_timer, float player_x, int player_width, float crawler_x[], float crawler_y[], float crawler_vx[], float crawler_vy[], int crawler_screen[], bool crawler_alive[], bool crawler_on_ground[], int crawler_hp[], int crawler_death_timer[], const int crawler_max_hp, const int max_crawlers, const int crawler_width, const int crawler_height, const int current_screen, const int max_screens) {
    if (spawned_count >= max_crawlers) return;
    if (spawn_timer > 0) { spawn_timer--; return; }

    int i = spawned_count;
    int target_screen = current_screen;
    crawler_alive[i] = true;
    crawler_hp[i] = crawler_max_hp;
    crawler_death_timer[i] = 0;
    crawler_x[i] = spawn_right_of_quinn_x(player_x, player_width, crawler_width, current_screen, max_screens, target_screen);
    crawler_screen[i] = target_screen;
    crawler_y[i] = (float)(-crawler_height);
    crawler_vy[i] = 0.0f;
    crawler_on_ground[i] = false;
    crawler_vx[i] = -2.4f;

    spawned_count++;
    spawn_timer = 200;
}

void update_crawlers(float crawler_x[], float crawler_y[], float crawler_vx[], float crawler_vy[], int crawler_screen[], bool crawler_alive[], bool crawler_on_ground[], int crawler_death_timer[], const int max_crawlers, const int crawler_width, const int crawler_height, const float gravity, const float terminal_velocity, const float time_scale, const int max_screens, float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level,
                     float refill_x[], float refill_y[], float refill_vy[], int refill_screen[], int refill_pickup_delay[], bool refill_active[], int& refill_next_slot, const int max_refills) {
    for (int i = 0; i < max_crawlers; i++) {
        if (!crawler_alive[i]) continue;

        // Hit-stun delay after fatal blow before crawler vanishes and spawns its refill reward
        if (crawler_death_timer[i] > 0) {
            crawler_death_timer[i]--;
            if (crawler_death_timer[i] <= 0) {
                crawler_alive[i] = false;
                spawn_refill(refill_x, refill_y, refill_vy, refill_screen, refill_pickup_delay, refill_active, refill_next_slot, max_refills,
                             crawler_x[i] + crawler_width * 0.5f, crawler_y[i] + crawler_height * 0.5f, crawler_screen[i]);
            }
            continue;
        }

        if (!crawler_on_ground[i]) {
            crawler_x[i] += crawler_vx[i] * time_scale;
            float old_bottom = crawler_y[i] + crawler_height;
            crawler_y[i] += crawler_vy[i] * time_scale;
            crawler_vy[i] += gravity * time_scale;
            if (crawler_vy[i] > terminal_velocity) crawler_vy[i] = terminal_velocity;

            float floor_y = find_floor(level_data, piece_count, current_level, crawler_screen[i], crawler_x[i], crawler_x[i] + crawler_width, old_bottom, crawler_y[i] + crawler_height);
            if (floor_y >= 0.0f) {
                crawler_y[i] = floor_y - crawler_height;
                crawler_vy[i] = 0.0f;
                crawler_on_ground[i] = true;
            } else if (crawler_y[i] > screen_y) {
                crawler_alive[i] = false;
                continue;
            }
        } else {
            crawler_x[i] += crawler_vx[i] * time_scale;
            float feet_y = crawler_y[i] + crawler_height;

            // Never reverse at block edges; drop down if walking off a raised platform
            float floor_below = find_floor(level_data, piece_count, current_level, crawler_screen[i], crawler_x[i], crawler_x[i] + crawler_width, feet_y - 2.0f, feet_y + 4.0f);
            if (floor_below < 0.0f) {
                crawler_on_ground[i] = false;
            }
        }

        // Advance across screens without reversing; disappear upon hitting the first frame boundary
        if (crawler_screen[i] == 1 && crawler_x[i] <= 0.0f) {
            crawler_alive[i] = false;
        } else if (crawler_x[i] + crawler_width < 0.0f) {
            crawler_screen[i]--;
            crawler_x[i] = (float)(screen_x - crawler_width);
            crawler_on_ground[i] = false;
        } else if (crawler_x[i] > screen_x) {
            if (crawler_screen[i] < max_screens) {
                crawler_screen[i]++;
                crawler_x[i] = 0.0f;
                crawler_on_ground[i] = false;
            } else {
                crawler_alive[i] = false;
            }
        }
    }
}


void display_crawlers(RenderWindow& window, Sprite& crawler_sprite, Texture& crawler_texture, float crawler_x[], float crawler_y[], int crawler_screen[], bool crawler_alive[], int crawler_death_timer[], const int max_crawlers, const int crawler_width, const int current_screen, const float crawler_scale) {
    crawler_sprite.setTexture(crawler_texture, true);
    for (int i = 0; i < max_crawlers; i++) {
        if (!crawler_alive[i] || crawler_screen[i] != current_screen) continue;
        crawler_sprite.setScale(-crawler_scale, crawler_scale);
        crawler_sprite.setPosition(crawler_x[i] + crawler_width, crawler_y[i]);
        window.draw(crawler_sprite);
    }
}

void init_blue_enemies(bool blue_alive[], int blue_hp[], const int max_blue_enemies, const int blue_max_hp) {
    for (int i = 0; i < max_blue_enemies; i++) {
        blue_alive[i] = false;
        blue_hp[i] = blue_max_hp;
    }
}

void spawn_next_blue_enemy(int& spawned_count, int& spawn_timer, float player_x, int player_width, float blue_x[], float blue_y[], float blue_vx[], float blue_vy[], int blue_jump_timer[], int blue_screen[], bool blue_alive[], bool blue_on_ground[], int blue_hp[], const int blue_max_hp, const int max_blue_enemies, const int blue_width, const int blue_height, const int current_screen, const int max_screens) {
    if (spawned_count >= max_blue_enemies) return;
    if (spawn_timer > 0) { spawn_timer--; return; }

    int i = spawned_count;
    int target_screen = current_screen;
    blue_alive[i] = true;
    blue_hp[i] = blue_max_hp;
    blue_x[i] = spawn_right_of_quinn_x(player_x, player_width, blue_width, current_screen, max_screens, target_screen);
    blue_screen[i] = target_screen;
    blue_y[i] = (float)(-blue_height);
    blue_vx[i] = 0.0f;
    blue_vy[i] = 0.0f;
    blue_on_ground[i] = false;
    blue_jump_timer[i] = 20 + rand() % 35;

    spawned_count++;
    spawn_timer = 200;
}

void update_blue_enemies(float blue_x[], float blue_y[], float blue_vx[], float blue_vy[], int blue_jump_timer[], int blue_screen[], bool blue_alive[], bool blue_on_ground[], const int max_blue_enemies, const int blue_width, const int blue_height, const float gravity, const float terminal_velocity, const float time_scale, const int max_screens, float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level) {
    for (int i = 0; i < max_blue_enemies; i++) {
        if (!blue_alive[i]) continue;

        if (blue_on_ground[i]) {
            if (blue_jump_timer[i] > 0) {
                blue_jump_timer[i]--;
            } else {
                float jump_speed_x = 2.6f + (float)(rand() % 15) / 10.0f;
                blue_vy[i] = -10.5f - (float)(rand() % 4);
                blue_vx[i] = -jump_speed_x;
                blue_on_ground[i] = false;
            }
        } else {
            blue_x[i] += blue_vx[i] * time_scale;

            // Advance across screens without reversing; disappear upon hitting the first frame boundary
            if (blue_screen[i] == 1 && blue_x[i] <= 0.0f) {
                blue_alive[i] = false;
                continue;
            } else if (blue_x[i] + blue_width < 0.0f) {
                blue_screen[i]--;
                blue_x[i] = (float)(screen_x - blue_width);
            } else if (blue_x[i] > screen_x) {
                if (blue_screen[i] < max_screens) {
                    blue_screen[i]++;
                    blue_x[i] = 0.0f;
                } else {
                    blue_alive[i] = false;
                    continue;
                }
            }

            float old_bottom = blue_y[i] + blue_height;
            blue_y[i] += blue_vy[i] * time_scale;
            blue_vy[i] += gravity * time_scale;
            if (blue_vy[i] > terminal_velocity) blue_vy[i] = terminal_velocity;

            float floor_y = -1.0f;
            if (blue_vy[i] >= 0.0f) {
                floor_y = find_floor(level_data, piece_count, current_level, blue_screen[i], blue_x[i], blue_x[i] + blue_width, old_bottom, blue_y[i] + blue_height);
            }
            if (floor_y >= 0.0f) {
                blue_y[i] = floor_y - blue_height;
                blue_vx[i] = 0.0f;
                blue_vy[i] = 0.0f;
                blue_on_ground[i] = true;
                blue_jump_timer[i] = 25 + rand() % 40;
            } else if (blue_y[i] > screen_y) {
                blue_alive[i] = false;
            }
        }
    }
}

void display_blue_enemies(RenderWindow& window, Sprite& blue_sprite, Texture& blue_stand_texture, Texture& blue_jump_texture, float blue_x[], float blue_y[], int blue_screen[], bool blue_alive[], bool blue_on_ground[], const int max_blue_enemies, const int blue_width, const int current_screen, const float blue_scale) {
    for (int i = 0; i < max_blue_enemies; i++) {
        if (!blue_alive[i] || blue_screen[i] != current_screen) continue;
        if (blue_on_ground[i]) blue_sprite.setTexture(blue_stand_texture, true);
        else blue_sprite.setTexture(blue_jump_texture, true);

        blue_sprite.setScale(-blue_scale, blue_scale);
        blue_sprite.setPosition(blue_x[i] + blue_width, blue_y[i]);
        window.draw(blue_sprite);
    }
}

void init_flying_insects(bool insect_alive[], int insect_hp[], const int max_insects, const int insect_max_hp) {
    for (int i = 0; i < max_insects; i++) {
        insect_alive[i] = false;
        insect_hp[i] = insect_max_hp;
    }
}

void spawn_next_flying_insect(int& spawned_count, int& spawn_timer, float player_x, int player_width, float insect_x[], float insect_y[], float insect_base_y[], float insect_vx[], float insect_wave_angle[], int insect_screen[], bool insect_alive[], int insect_hp[], const int insect_max_hp, const int max_insects, const int insect_width, const int insect_height, const int current_screen, const int max_screens, const int ground_y) {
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
    insect_hp[i] = insect_max_hp;
    insect_screen[i] = target_screen;
    insect_base_y[i] = (float)(min_fly_y + rand() % (max_fly_y - min_fly_y));
    insect_wave_angle[i] = (float)(rand() % 628) / 100.0f;
    insect_y[i] = insect_base_y[i] + sin(insect_wave_angle[i]) * 45.0f;

    // Spawn from the right side ahead of Quinn (never on Quinn's left)
    insect_x[i] = right_spawn_x;
    insect_vx[i] = -3.2f;

    spawned_count++;
    spawn_timer = 200;
}

void update_flying_insects(float insect_x[], float insect_y[], float insect_base_y[], float insect_vx[], float insect_wave_angle[], int insect_screen[], bool insect_alive[], const int max_insects, const int insect_width, const int insect_height, const float time_scale, const int max_screens, const int ground_y) {
    for (int i = 0; i < max_insects; i++) {
        if (!insect_alive[i]) continue;
        insect_x[i] += insect_vx[i] * time_scale;

        // Advance across screens without reversing; disappear upon hitting the first frame boundary
        if (insect_screen[i] == 1 && insect_x[i] <= 0.0f) {
            insect_alive[i] = false;
            continue;
        } else if (insect_x[i] + insect_width < 0.0f) {
            insect_screen[i]--;
            insect_x[i] = (float)(screen_x - insect_width);
        } else if (insect_x[i] > screen_x) {
            if (insect_screen[i] < max_screens) {
                insect_screen[i]++;
                insect_x[i] = 0.0f;
            } else {
                insect_alive[i] = false;
                continue;
            }
        }

        insect_wave_angle[i] += 0.07f * time_scale;
        insect_y[i] = insect_base_y[i] + sin(insect_wave_angle[i]) * 45.0f;
        if (insect_y[i] < 0.0f) insect_y[i] = 0.0f;
        else if (insect_y[i] + insect_height > ground_y) insect_y[i] = (float)(ground_y - insect_height);
    }
}

void display_flying_insects(RenderWindow& window, Sprite& insect_sprite, Texture& insect_texture, float insect_x[], float insect_y[], int insect_screen[], bool insect_alive[], const int max_insects, const int insect_width, const int current_screen, const float insect_scale) {
    insect_sprite.setTexture(insect_texture, true);
    for (int i = 0; i < max_insects; i++) {
        if (!insect_alive[i] || insect_screen[i] != current_screen) continue;
        insect_sprite.setScale(-insect_scale, insect_scale);
        insect_sprite.setPosition(insect_x[i] + insect_width, insect_y[i]);
        window.draw(insect_sprite);
    }
}

void init_refills(bool active[], int screen[], int pickup_delay[], const int max_items) {
    for (int i = 0; i < max_items; ++i) {
        active[i] = false;
        screen[i] = 1;
        pickup_delay[i] = 0;
    }
}

void spawn_refill(float x[], float y[], float vy[], int screen[], int pickup_delay[], bool active[], int& next_slot, const int max_items, float sx, float sy, int item_screen) {
    int slot = -1;
    for (int i = 0; i < max_items; ++i) if (!active[i]) { slot = i; break; }
    if (slot < 0) { slot = next_slot; next_slot = (next_slot + 1) % max_items; }
    active[slot] = true;
    screen[slot] = item_screen;
    x[slot] = sx - 16.0f;
    y[slot] = sy - 16.0f;
    vy[slot] = -12.0f;
    pickup_delay[slot] = 20; // Same pickup delay before display/collection as coins
}

void update_refills(float x[], float y[], float vy[], int screen[], int pickup_delay[], bool active[], const int max_items, const float g, const int current_screen,
                    float px, float py, int pw, int ph, int& magnum_ammo, const int max_magnum_ammo, int& magnum_boost_timer, Sound& pickup_sound, float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level) {
    const float item_size = 36.0f;
    for (int i = 0; i < max_items; ++i) {
        if (!active[i]) continue;
        if (pickup_delay[i] > 0) pickup_delay[i]--;

        float next_y = y[i] + vy[i];
        float item_floor = -1.0f;
        if (vy[i] >= 0.0f) {
            item_floor = find_floor(level_data, piece_count, current_level, screen[i], x[i], x[i] + item_size, y[i] + item_size, next_y + item_size);
        }
        if (item_floor >= 0.0f) {
            y[i] = item_floor - item_size;
            vy[i] = 0.0f;
        } else {
            y[i] = next_y;
            vy[i] += g;
            if (y[i] > screen_y) { active[i] = false; continue; }
        }

        if (screen[i] == current_screen && pickup_delay[i] <= 0) {
            if (px < x[i] + item_size && px + pw > x[i] && py < y[i] + item_size && py + ph > y[i]) {
                active[i] = false;
                pickup_sound.play();
                // Page 11: Killing a Spiked Crawler rewards extra ammo or a temporary damage boost for .44 Magnum
                if (rand() % 2 == 0) {
                    magnum_ammo = min(max_magnum_ammo, magnum_ammo + 5);
                } else {
                    magnum_boost_timer = 420; // 7 seconds of 2x Magnum damage
                }
            }
        }
    }
}

void display_refills(RenderWindow& window, Sprite& sprite, Texture& texture, float x[], float y[], int screen[], bool active[], const int max_items, int current_screen) {
    sprite.setTexture(texture, true);
    const unsigned int texture_width = texture.getSize().x;
    const unsigned int texture_height = texture.getSize().y;
    float scale = texture_height > 0 ? 36.0f / (float)texture_height : 1.0f;
    sprite.setScale(scale, scale);
    for (int i = 0; i < max_items; ++i) {
        if (!active[i] || screen[i] != current_screen) continue;
        sprite.setPosition(x[i], y[i]);
        window.draw(sprite);
    }
}

void init_coins(bool coin_active[], int coin_screen[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], const int max_coins) {
    for (int i = 0; i < max_coins; i++) {
        coin_active[i] = false;
        coin_screen[i] = 1;
        coin_frame[i] = 0;
        coin_anim_timer[i] = 0;
        coin_pickup_delay[i] = 0;
    }
}

void spawn_coin(float coin_x[], float coin_y[], float coin_vy[], int coin_screen[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], bool coin_active[], int& coin_next_slot, const int max_coins, float spawn_x, float spawn_y, int item_screen) {
    int slot = -1;
    for (int i = 0; i < max_coins; i++) { if (!coin_active[i]) { slot = i; break; } }
    if (slot == -1) { slot = coin_next_slot; coin_next_slot = (coin_next_slot + 1) % max_coins; }

    coin_active[slot] = true;
    coin_screen[slot] = item_screen;
    coin_x[slot] = spawn_x;
    coin_y[slot] = spawn_y;
    coin_vy[slot] = -12.0f;
    coin_frame[slot] = 0;
    coin_anim_timer[slot] = 0;
    coin_pickup_delay[slot] = 20;
}

void update_coins(float coin_x[], float coin_y[], float coin_vy[], int coin_screen[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], bool coin_active[], const int max_coins, const float coin_gravity, const int current_screen, const float coin_radius, float player_x, float player_y, int player_width, int player_height, Sound& coin_sound, int& coins_collected, float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level) {
    for (int i = 0; i < max_coins; i++) {
        if (!coin_active[i]) continue;
        if (coin_pickup_delay[i] > 0) coin_pickup_delay[i]--;

        coin_anim_timer[i]++;
        if (coin_anim_timer[i] >= 4) { coin_anim_timer[i] = 0; coin_frame[i] = (coin_frame[i] + 1) % 6; }

        float next_y = coin_y[i] + coin_vy[i];
        float coin_floor = -1.0f;
        if (coin_vy[i] >= 0.0f) {
            coin_floor = find_floor(level_data, piece_count, current_level, coin_screen[i], coin_x[i] - coin_radius, coin_x[i] + coin_radius, coin_y[i] + coin_radius, next_y + coin_radius);
        }
        if (coin_floor >= 0.0f) {
            coin_y[i] = coin_floor - coin_radius;
            coin_vy[i] = 0.0f;
        } else {
            coin_y[i] = next_y;
            coin_vy[i] += coin_gravity;
            if (coin_y[i] - coin_radius > screen_y) { coin_active[i] = false; continue; }
        }

        if (coin_screen[i] == current_screen && coin_pickup_delay[i] <= 0) {
            float coin_left = coin_x[i] - coin_radius;
            float coin_top = coin_y[i] - coin_radius;
            float coin_size = coin_radius * 2.0f;
            if (player_x < coin_left + coin_size && player_x + player_width > coin_left &&
                player_y < coin_top + coin_size && player_y + player_height > coin_top) {
                coin_active[i] = false;
                coins_collected++;
                coin_sound.play();
            }
        }
    }
}

void display_coins(RenderWindow& window, Sprite& coin_sprite, Texture& coin_texture, float coin_x[], float coin_y[], int coin_screen[], int coin_frame[], bool coin_active[], const int max_coins, const int current_screen, const int coin_frame_w, const int coin_frame_h, const float coin_scale) {
    coin_sprite.setTexture(coin_texture, false);
    coin_sprite.setOrigin(coin_frame_w * 0.5f, coin_frame_h * 0.5f);
    coin_sprite.setScale(coin_scale, coin_scale);
    for (int i = 0; i < max_coins; i++) {
        if (!coin_active[i] || coin_screen[i] != current_screen) continue;
        coin_sprite.setTextureRect(IntRect(coin_frame[i] * coin_frame_w, 0, coin_frame_w, coin_frame_h));
        coin_sprite.setPosition(coin_x[i], coin_y[i]);
        window.draw(coin_sprite);
    }
}

// One line of PressStart2P text. The font is monospaced: every character is exactly 'size' px wide.
// Writes 'value' into out[] as text, right-aligned with leading spaces up to 'width' characters
void number_to_text(int value, int width, char out[]) {
    if (value < 0) value = 0;
    char digits[12];
    int count = 0;
    do {
        digits[count++] = (char)('0' + value % 10);
        value /= 10;
    } while (value > 0);

    int pos = 0;
    for (int i = count; i < width; ++i) out[pos++] = ' ';
    for (int i = count - 1; i >= 0; --i) out[pos++] = digits[i];
    out[pos] = '\0';
}

// One line of PressStart2P text. The font is monospaced: every character is exactly 'size' px wide.
void draw_hud_text(RenderWindow& window, Font& font, const char text[], float x, float y, unsigned int size) {
    Text label(text, font, size);
    label.setFillColor(Color::White);
    label.setPosition(x, y);
    window.draw(label);
}

// Draw HUD rectangles directly with SFML shapes; no generated pixel texture/Image.
void draw_hud_rect(RenderWindow& window, float x, float y, float w, float h, Color color) {
    RectangleShape rect;
    rect.setSize(Vector2f(w, h));
    rect.setPosition(x, y);
    rect.setFillColor(color);
    window.draw(rect);
}

// Segmented bar like the NES one: 'filled' bright segments followed by empty (black, light outline) segments.
void draw_hud_bar(RenderWindow& window, float x, float y, int filled, int total, Color fill_color, Color edge_color, float seg_w, float seg_h) {
    const float gap = 3.0f;
    for (int i = 0; i < total; ++i) {
        float sx = x + i * (seg_w + gap);
        if (i < filled) {
            draw_hud_rect(window, sx, y, seg_w, seg_h, fill_color);
        } else {
            draw_hud_rect(window, sx, y, seg_w, seg_h, edge_color);
            draw_hud_rect(window, sx + 1.0f, y + 1.0f, seg_w - 2.0f, seg_h - 2.0f, Color::Black);
        }
    }
}

void display_hud(RenderWindow& window, Font& font, bool font_loaded, Sprite& hud_sprite,
                 Texture& weapon_texture, Texture& bullet_texture, Texture& grenade_texture, Texture& coin_texture,
                 const int coin_frame_w, const int coin_frame_h,
                 int current_level, int score, int time_left, int lives, int coins_collected, int magnum_ammo, int grenades_left,
                 int selected_weapon, int player_hp, const int base_max_hp, float enemy_ratio, float hud_top) {
    const unsigned int fs = 28;                 // text size (px per character)
    const float row1 = hud_top + 34.0f;
    const float row2 = hud_top + 80.0f;
    const float row3 = hud_top + 126.0f;
    const float icon = 32.0f;                   // icon box for the small ammo / coin icons

    // ---- Column 1: SCORE / STAGE ----
    if (font_loaded) {
        char score_text[16];
        number_to_text(score, 6, score_text);
        draw_hud_text(window, font, "SCORE", 30.0f, row1, fs);
        draw_hud_text(window, font, score_text, 30.0f, row2, fs);
        char stage_text[16] = "STAGE 2-1";
        stage_text[8] = (char)('0' + current_level);
        draw_hud_text(window, font, stage_text, 30.0f, row3, fs);
    }

    // ---- Column 2: .44 Magnum bullets (row 1) and grenades (row 2) ----
    int bullet_w = (int)bullet_texture.getSize().x;
    int bullet_h = (int)bullet_texture.getSize().y;
    if (bullet_w > 0 && bullet_h > 0) {
        float s = icon / (float)(bullet_w > bullet_h ? bullet_w : bullet_h);
        hud_sprite.setTexture(bullet_texture, true);
        hud_sprite.setScale(s, s);
        hud_sprite.setPosition(310.0f, row1 + (icon - bullet_h * s) * 0.5f);
        hud_sprite.setColor(magnum_ammo > 0 ? Color::White : Color(90, 90, 90));
        window.draw(hud_sprite);
    }
    int grenade_tex_w = (int)grenade_texture.getSize().x;
    int grenade_h = (int)grenade_texture.getSize().y;
    if (grenade_tex_w > 0 && grenade_h > 0) {
        int grenade_w = (grenade_tex_w >= 3) ? (grenade_tex_w / 3) : grenade_tex_w;   // first frame of grenade.png
        float s = icon / (float)(grenade_w > grenade_h ? grenade_w : grenade_h);
        hud_sprite.setTexture(grenade_texture, true);
        hud_sprite.setTextureRect(IntRect(0, 0, grenade_w, grenade_h));
        hud_sprite.setScale(s, s);
        hud_sprite.setPosition(310.0f + (icon - grenade_w * s) * 0.5f, row2 + (icon - grenade_h * s) * 0.5f);
        hud_sprite.setColor(grenades_left > 0 ? Color::White : Color(90, 90, 90));
        window.draw(hud_sprite);
    }
    if (font_loaded) {
        char ammo_text[16];
        number_to_text(magnum_ammo, 1, ammo_text);
        draw_hud_text(window, font, ammo_text, 354.0f, row1, fs);
        number_to_text(grenades_left, 1, ammo_text);
        draw_hud_text(window, font, ammo_text, 354.0f, row2, fs);
    }
    hud_sprite.setColor(Color::White);

    // ---- Column 3: TIME, and the three weapon boxes (rows 2-3) ----
    if (font_loaded) {
        char time_text[24] = "TIME ";
        number_to_text(time_left, 3, time_text + 5);
        draw_hud_text(window, font, time_text, 430.0f, row1, fs);
    }
    int weapon_tex_w = (int)weapon_texture.getSize().x;
    int weapon_tex_h = (int)weapon_texture.getSize().y;
    if (weapon_tex_w >= 3 && weapon_tex_h > 0) {
        const int cell_w = weapon_tex_w / 3;
        const float box_h = 74.0f;
        const float s = box_h / (float)weapon_tex_h;
        const float box_w = cell_w * s;
        const float box_y = row2;
        for (int i = 0; i < 3; ++i) {
            float bx = 430.0f + i * (box_w + 8.0f);
            hud_sprite.setTexture(weapon_texture, true);
            hud_sprite.setTextureRect(IntRect(i * cell_w, 0, cell_w, weapon_tex_h));
            hud_sprite.setScale(s, s);
            hud_sprite.setPosition(bx, box_y);
            hud_sprite.setColor(i == selected_weapon ? Color::White : Color(110, 110, 110));
            window.draw(hud_sprite);
            if (i == selected_weapon) {
                // Orange frame (3 px) around the selected weapon
                Color orange(255, 170, 60);
                draw_hud_rect(window, bx, box_y, box_w, 3.0f, orange);
                draw_hud_rect(window, bx, box_y + box_h - 3.0f, box_w, 3.0f, orange);
                draw_hud_rect(window, bx, box_y, 3.0f, box_h, orange);
                draw_hud_rect(window, bx + box_w - 3.0f, box_y, 3.0f, box_h, orange);
            }
        }
        hud_sprite.setColor(Color::White);
    }

    // ---- Column 4: lives ("P2") and collected coins ----
    if (font_loaded) {
        char lives_text[16] = "P";
        number_to_text(lives, 1, lives_text + 1);
        draw_hud_text(window, font, lives_text, 690.0f, row1, fs);
    }
    if (coin_texture.getSize().x > 0 && coin_frame_h > 0) {
        float s = icon / (float)coin_frame_h;
        hud_sprite.setTexture(coin_texture, true);
        hud_sprite.setTextureRect(IntRect(0, 0, coin_frame_w, coin_frame_h));
        hud_sprite.setScale(s, s);
        hud_sprite.setPosition(800.0f, row1);
        window.draw(hud_sprite);
    }
    if (font_loaded) {
        char coin_text[16];
        number_to_text(coins_collected, 1, coin_text);
        draw_hud_text(window, font, coin_text, 842.0f, row1, fs);
    }

    // ---- Health bars: P = Quinn, E = enemy/boss (only drawn when enemy_ratio >= 0) ----
    const int segments = 24;
    const float bar_x = 730.0f;
    int filled = 0;
    if (player_hp > 0) {
        int capped = player_hp > base_max_hp ? base_max_hp : player_hp;
        filled = (capped * segments + base_max_hp - 1) / base_max_hp;
    }
    // Chicken overheal (HP above the normal maximum) turns the full bar gold
    Color hp_color = (player_hp > base_max_hp) ? Color(255, 215, 80) : Color(245, 175, 100);
    draw_hud_bar(window, bar_x, row2 + 2.0f, filled, segments, hp_color, Color(210, 210, 210), 12.0f, 24.0f);
    if (font_loaded) {
        draw_hud_text(window, font, "P", 690.0f, row2, fs);
        draw_hud_text(window, font, "E", 690.0f, row3, fs);
    }
    if (enemy_ratio >= 0.0f) {
        int enemy_filled = (int)(enemy_ratio * segments + 0.999f);
        draw_hud_bar(window, bar_x, row3 + 2.0f, enemy_filled, segments, Color(220, 60, 40), Color(210, 210, 210), 12.0f, 24.0f);
    }
}

// Identical generation & 6-second lifetime instructions for the 2 Clocks and 2 Chickens per level (Pages 11-12)
void init_level_powerups(float x[], float y[], float vy[], int screen[], int spawn_delay[], int life_timer[], bool active[], const int count, const int max_screens) {
    // Start items on Quinn's starting screen, positioned on random grid cells.
    for (int i = 0; i < count; ++i) {
        active[i] = true;
        screen[i] = 1;
        const int grid_cell = 80;
        const int grid_columns = (screen_x - 80) / grid_cell;
        const int grid_rows = ((screen_y - HUD_HEIGHT) - 80) / grid_cell;
        x[i] = 40.0f + (float)(rand() % grid_columns) * (float)grid_cell;
        y[i] = 40.0f + (float)(rand() % grid_rows) * (float)grid_cell;
        vy[i] = 0.0f;
        spawn_delay[i] = 0;
        life_timer[i] = 360;
    }
}

void update_level_powerups(float x[], float y[], float vy[], int screen[], int spawn_delay[], int life_timer[], bool active[], const int count, const float g, const int current_screen,
                           float px, float py, int pw, int ph, int& time_dilation_timer, int& player_hp, int& damage_reduction_timer, bool is_clock, Sound& pickup_sound, float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level) {
    const float item_size = 40.0f;
    for (int i = 0; i < count; ++i) {
        // Each type has exactly two spawn slots for the level.
        // Once collected or expired, an item stays gone; no respawning creates extras.
        if (!active[i]) {
            continue;
        }

        // Disappears after 6 seconds if not collected
        life_timer[i]--;
        if (life_timer[i] <= 0) {
            active[i] = false;
            continue;
        }

        float next_y = y[i] + vy[i];
        float floor_y = -1.0f;
        if (vy[i] >= 0.0f) {
            floor_y = find_floor(level_data, piece_count, current_level, screen[i], x[i], x[i] + item_size, y[i] + item_size, next_y + item_size);
        }
        if (floor_y >= 0.0f) {
            y[i] = floor_y - item_size;
            vy[i] = 0.0f;
        } else {
            y[i] = next_y;
            vy[i] += g;
            if (y[i] > screen_y) {
                active[i] = false;
                continue;
            }
        }

        if (screen[i] == current_screen) {
            if (px < x[i] + item_size && px + pw > x[i] && py < y[i] + item_size && py + ph > y[i]) {
                active[i] = false;
                pickup_sound.play();
                if (is_clock) {
                    // Page 11: Time Dilation — enemies, projectiles and bullets move at 50% speed for 7s
                    time_dilation_timer = 420;
                } else {
                    // Page 12: Health Regeneration — restores 100 HP (carries over into next life) & 75% damage reduction for 4s
                    player_hp += 100;
                    damage_reduction_timer = 240;
                }
            }
        }
    }
}

void display_level_powerups(RenderWindow& window, Sprite& sprite, Texture& texture, float x[], float y[], int screen[], bool active[], const int count, int current_screen, float target_size) {
    sprite.setTexture(texture, true);
    const unsigned int texture_width = texture.getSize().x;
    const unsigned int texture_height = texture.getSize().y;
    float scale = texture_height > 0 ? target_size / (float)texture_height : 1.0f;
    sprite.setScale(scale, scale);
    for (int i = 0; i < count; ++i) {
        if (!active[i] || screen[i] != current_screen) continue;
        sprite.setPosition(x[i], y[i]);
        window.draw(sprite);
    }
}

void display_level_cleared(RenderWindow& window, Font& font, bool font_loaded, int score, int time_left, float playfield_bottom) {
    draw_hud_rect(window, 0.0f, 0.0f, (float)screen_x, playfield_bottom, Color(0, 0, 0, 175));

    if (!font_loaded) return;

    const float center_x = (float)screen_x * 0.5f;
    const float center_y = playfield_bottom * 0.5f;

    // PressStart2P is monospaced: each character is 'size' px wide
    const unsigned int title_size = 56;
    const int title_chars = 13; // "LEVEL CLEARED"
    draw_hud_text(window, font, "LEVEL CLEARED", center_x - (title_chars * title_size) * 0.5f, center_y - 80.0f, title_size);

    const unsigned int info_size = 32;
    char score_buf[32] = "SCORE ";
    number_to_text(score, 6, score_buf + 6);
    const int score_chars = 12; // "SCORE " (6) + 6 digits
    draw_hud_text(window, font, score_buf, center_x - (score_chars * info_size) * 0.5f, center_y + 8.0f, info_size);

    char time_buf[32] = "TIME  ";
    number_to_text(time_left, 3, time_buf + 6);
    const int time_chars = 9; // "TIME  " (6) + 3 digits
    draw_hud_text(window, font, time_buf, center_x - (time_chars * info_size) * 0.5f, center_y + 56.0f, info_size);
}
// ==================== 4. LEOPARDS (Fast Ground Predators + Pounce) ====================
void init_leopards(bool leopard_alive[], int leopard_hp[], const int max_leopards, const int leopard_max_hp) {
    for (int i = 0; i < max_leopards; i++) {
        leopard_alive[i] = false;
        leopard_hp[i] = leopard_max_hp;
    }
}

void spawn_next_leopard(int& spawned_count, int& spawn_timer, float player_x, int player_width,
                        float leopard_x[], float leopard_y[], float leopard_vx[], float leopard_vy[],
                        int leopard_screen[], int leopard_frame[], int leopard_anim_timer[],
                        bool leopard_alive[], bool leopard_on_ground[], bool leopard_pounced[],
                        int leopard_hp[], const int leopard_max_hp, const int level_limit,
                        const int leopard_width, const int leopard_height,
                        const int current_screen, const int max_screens) {
    if (spawned_count >= level_limit) return;
    if (spawn_timer > 0) { spawn_timer--; return; }

    int i = spawned_count;
    int target_screen = current_screen;
    leopard_alive[i] = true;
    leopard_hp[i] = leopard_max_hp;
    leopard_x[i] = spawn_right_of_quinn_x(player_x, player_width, leopard_width, current_screen, max_screens, target_screen);
    leopard_screen[i] = target_screen;
    leopard_y[i] = (float)(-leopard_height);
    leopard_vx[i] = -6.8f; // Fast sprint speed
    leopard_vy[i] = 0.0f;
    leopard_frame[i] = 0;
    leopard_anim_timer[i] = 0;
    leopard_on_ground[i] = false;
    leopard_pounced[i] = false;

    spawned_count++;
    spawn_timer = 150;
}

void update_leopards(float leopard_x[], float leopard_y[], float leopard_vx[], float leopard_vy[],
                     int leopard_screen[], int leopard_frame[], int leopard_anim_timer[],
                     bool leopard_alive[], bool leopard_on_ground[], bool leopard_pounced[],
                     const int level_limit, const int leopard_width, const int leopard_height,
                     const float gravity, const float terminal_velocity, const float time_scale,
                     const int max_screens, float player_x, int current_screen,
                     float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level) {
    for (int i = 0; i < level_limit; i++) {
        if (!leopard_alive[i]) continue;

        // Smooth 4-frame running cycle (frames 0..3)
        if (++leopard_anim_timer[i] >= 5) {
            leopard_anim_timer[i] = 0;
            leopard_frame[i] = (leopard_frame[i] + 1) % 4;
        }

        // Pounce toward Quinn when within 260px on the same screen
        if (leopard_on_ground[i] && !leopard_pounced[i] && leopard_screen[i] == current_screen) {
            float dist = leopard_x[i] - player_x;
            if (dist > 40.0f && dist < 260.0f) {
                leopard_vy[i] = -12.5f;
                leopard_vx[i] = -8.2f;
                leopard_on_ground[i] = false;
                leopard_pounced[i] = true;
            }
        }

        leopard_x[i] += leopard_vx[i] * time_scale;

        if (!leopard_on_ground[i]) {
            float old_bottom = leopard_y[i] + leopard_height;
            leopard_y[i] += leopard_vy[i] * time_scale;
            leopard_vy[i] += gravity * time_scale;
            if (leopard_vy[i] > terminal_velocity) leopard_vy[i] = terminal_velocity;

            float floor_y = -1.0f;
            if (leopard_vy[i] >= 0.0f) {
                floor_y = find_floor(level_data, piece_count, current_level, leopard_screen[i],
                                     leopard_x[i], leopard_x[i] + leopard_width, old_bottom, leopard_y[i] + leopard_height);
            }
            if (floor_y >= 0.0f) {
                leopard_y[i] = floor_y - leopard_height;
                leopard_vy[i] = 0.0f;
                leopard_vx[i] = -6.8f;
                leopard_on_ground[i] = true;
            } else if (leopard_y[i] > screen_y) {
                leopard_alive[i] = false;
                continue;
            }
        } else {
            float feet_y = leopard_y[i] + leopard_height;
            float floor_below = find_floor(level_data, piece_count, current_level, leopard_screen[i],
                                           leopard_x[i], leopard_x[i] + leopard_width, feet_y - 2.0f, feet_y + 4.0f);
            if (floor_below < 0.0f) leopard_on_ground[i] = false;
        }

        if (leopard_screen[i] == 1 && leopard_x[i] <= 0.0f) {
            leopard_alive[i] = false;
        } else if (leopard_x[i] + leopard_width < 0.0f) {
            leopard_screen[i]--;
            leopard_x[i] = (float)(screen_x - leopard_width);
            leopard_on_ground[i] = false;
        } else if (leopard_x[i] > screen_x) {
            if (leopard_screen[i] < max_screens) {
                leopard_screen[i]++;
                leopard_x[i] = 0.0f;
                leopard_on_ground[i] = false;
            } else {
                leopard_alive[i] = false;
            }
        }
    }
}

void display_leopards(RenderWindow& window, Sprite& leopard_sprite, Texture& leopard_texture,
                      float leopard_x[], float leopard_y[], int leopard_screen[], int leopard_frame[],
                      bool leopard_alive[], const int level_limit, const int frame_w, const int frame_h,
                      const int current_screen, const float leopard_scale) {
    leopard_sprite.setTexture(leopard_texture, false);
    for (int i = 0; i < level_limit; i++) {
        if (!leopard_alive[i] || leopard_screen[i] != current_screen) continue;
        int f = leopard_frame[i] % 4;
        leopard_sprite.setTextureRect(IntRect(f * frame_w, 0, frame_w, frame_h));
        leopard_sprite.setScale(leopard_scale, leopard_scale);
        leopard_sprite.setPosition(leopard_x[i], leopard_y[i]);
        window.draw(leopard_sprite);
    }
}

// ==================== 5. GREEN SHOOTERS (Stationary Turrets) ====================
void init_green_shooters(bool shooter_alive[], int shooter_hp[], const int max_shooters, const int shooter_max_hp) {
    for (int i = 0; i < max_shooters; i++) {
        shooter_alive[i] = false;
        shooter_hp[i] = shooter_max_hp;
    }
}

void spawn_next_green_shooter(int& spawned_count, int& spawn_timer, float player_x, int player_width,
                              float shooter_x[], float shooter_y[], float shooter_vy[],
                              int shooter_screen[], int shooter_shoot_timer[], int shooter_frame[], int shooter_anim_timer[],
                              bool shooter_alive[], bool shooter_on_ground[],
                              int shooter_hp[], const int shooter_max_hp, const int level_limit,
                              const int shooter_width, const int shooter_height,
                              const int current_screen, const int max_screens) {
    if (spawned_count >= level_limit) return;
    if (spawn_timer > 0) { spawn_timer--; return; }

    int i = spawned_count;
    int target_screen = current_screen;
    shooter_alive[i] = true;
    shooter_hp[i] = shooter_max_hp;
    shooter_x[i] = spawn_right_of_quinn_x(player_x, player_width, shooter_width, current_screen, max_screens, target_screen);
    shooter_screen[i] = target_screen;
    shooter_y[i] = (float)(-shooter_height);
    shooter_vy[i] = 0.0f;
    shooter_on_ground[i] = false;
    shooter_shoot_timer[i] = 90 + (i * 25);
    shooter_frame[i] = 0;
    shooter_anim_timer[i] = 0;

    spawned_count++;
    spawn_timer = 190;
}

void update_green_shooters(float shooter_x[], float shooter_y[], float shooter_vy[],
                           int shooter_screen[], int shooter_shoot_timer[], int shooter_frame[], int shooter_anim_timer[],
                           bool shooter_alive[], bool shooter_on_ground[],
                           const int level_limit, const int shooter_width, const int shooter_height,
                           const float gravity, const float terminal_velocity, const float time_scale,
                           const int max_screens, float player_x, int current_screen,
                           float fireball_x[], float fireball_y[], float fireball_vx[],
                           int fireball_screen[], bool fireball_active[], bool fireball_from_player[],
                           const int max_fireballs, Sound& explosion_sound,
                           float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level) {
    for (int i = 0; i < level_limit; i++) {
        if (!shooter_alive[i]) continue;

        if (!shooter_on_ground[i]) {
            float old_bottom = shooter_y[i] + shooter_height;
            shooter_y[i] += shooter_vy[i] * time_scale;
            shooter_vy[i] += gravity * time_scale;
            if (shooter_vy[i] > terminal_velocity) shooter_vy[i] = terminal_velocity;

            float floor_y = find_floor(level_data, piece_count, current_level, shooter_screen[i],
                                       shooter_x[i], shooter_x[i] + shooter_width, old_bottom, shooter_y[i] + shooter_height);
            if (floor_y >= 0.0f) {
                shooter_y[i] = floor_y - shooter_height;
                shooter_vy[i] = 0.0f;
                shooter_on_ground[i] = true;
            } else if (shooter_y[i] > screen_y) {
                shooter_alive[i] = false;
                continue;
            }
        }

        // Stationary guard: never walks horizontally, only aims & shoots low fireballs
        if (shooter_on_ground[i] && shooter_screen[i] == current_screen) {
            if (shooter_shoot_timer[i] > 0) {
                shooter_shoot_timer[i]--;
                if (shooter_shoot_timer[i] > 24) shooter_frame[i] = 0;      // Idle stance
                else if (shooter_shoot_timer[i] > 12) shooter_frame[i] = 1; // Aim windup
                else shooter_frame[i] = 2;                                  // Recoil / muzzle flash
            } else {
                shooter_frame[i] = 3;
                float spawn_fx = shooter_x[i] - 18.0f;
                float spawn_fy = shooter_y[i] + shooter_height * 0.42f;
                spawn_fireball(fireball_x, fireball_y, fireball_vx, fireball_screen, fireball_active, fireball_from_player,
                               max_fireballs, spawn_fx, spawn_fy, -8.5f, shooter_screen[i], false, explosion_sound);
                shooter_shoot_timer[i] = 135;
            }
        } else {
            shooter_frame[i] = 0;
        }
    }
}

void display_green_shooters(RenderWindow& window, Sprite& shooter_sprite, Texture& shooter_texture,
                            float shooter_x[], float shooter_y[], int shooter_screen[], int shooter_frame[],
                            bool shooter_alive[], const int level_limit, const int frame_w, const int frame_h,
                            const int current_screen, const float shooter_scale) {
    shooter_sprite.setTexture(shooter_texture, false);
    for (int i = 0; i < level_limit; i++) {
        if (!shooter_alive[i] || shooter_screen[i] != current_screen) continue;
        int f = shooter_frame[i] % 4;
        shooter_sprite.setTextureRect(IntRect(f * frame_w, 0, frame_w, frame_h));
        shooter_sprite.setScale(shooter_scale, shooter_scale);
        shooter_sprite.setPosition(shooter_x[i], shooter_y[i]);
        window.draw(shooter_sprite);
    }
}

// ==================== 6. TRIBAL WARRIORS (Walk + Swing + Contact Damage) ====================
void init_tribal_warriors(bool warrior_alive[], int warrior_hp[], const int max_warriors, const int warrior_max_hp) {
    for (int i = 0; i < max_warriors; i++) {
        warrior_alive[i] = false;
        warrior_hp[i] = warrior_max_hp;
    }
}

void spawn_next_tribal_warrior(int& spawned_count, int& spawn_timer, float player_x, int player_width,
                               float warrior_x[], float warrior_y[], float warrior_vx[], float warrior_vy[],
                               int warrior_screen[], int warrior_frame[], int warrior_anim_timer[],
                               bool warrior_alive[], bool warrior_on_ground[],
                               int warrior_hp[], const int warrior_max_hp, const int level_limit,
                               const int warrior_width, const int warrior_height,
                               const int current_screen, const int max_screens) {
    if (spawned_count >= level_limit) return;
    if (spawn_timer > 0) { spawn_timer--; return; }

    int i = spawned_count;
    int target_screen = current_screen;
    warrior_alive[i] = true;
    warrior_hp[i] = warrior_max_hp;
    warrior_x[i] = spawn_right_of_quinn_x(player_x, player_width, warrior_width, current_screen, max_screens, target_screen);
    warrior_screen[i] = target_screen;
    warrior_y[i] = (float)(-warrior_height);
    warrior_vx[i] = -2.8f;
    warrior_vy[i] = 0.0f;
    warrior_frame[i] = 0;
    warrior_anim_timer[i] = 0;
    warrior_on_ground[i] = false;

    spawned_count++;
    spawn_timer = 175;
}

void update_tribal_warriors(float warrior_x[], float warrior_y[], float warrior_vx[], float warrior_vy[],
                            int warrior_screen[], int warrior_frame[], int warrior_anim_timer[],
                            bool warrior_alive[], bool warrior_on_ground[],
                            const int level_limit, const int warrior_width, const int warrior_height,
                            const float gravity, const float terminal_velocity, const float time_scale,
                            const int max_screens, float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level) {
    for (int i = 0; i < level_limit; i++) {
        if (!warrior_alive[i]) continue;

        // Smooth 5-frame walking + stick-swinging animation (frames 0..4)
        if (++warrior_anim_timer[i] >= 7) {
            warrior_anim_timer[i] = 0;
            warrior_frame[i] = (warrior_frame[i] + 1) % 5;
        }

        warrior_x[i] += warrior_vx[i] * time_scale;

        if (!warrior_on_ground[i]) {
            float old_bottom = warrior_y[i] + warrior_height;
            warrior_y[i] += warrior_vy[i] * time_scale;
            warrior_vy[i] += gravity * time_scale;
            if (warrior_vy[i] > terminal_velocity) warrior_vy[i] = terminal_velocity;

            float floor_y = -1.0f;
            if (warrior_vy[i] >= 0.0f) {
                floor_y = find_floor(level_data, piece_count, current_level, warrior_screen[i],
                                     warrior_x[i], warrior_x[i] + warrior_width, old_bottom, warrior_y[i] + warrior_height);
            }
            if (floor_y >= 0.0f) {
                warrior_y[i] = floor_y - warrior_height;
                warrior_vy[i] = 0.0f;
                warrior_on_ground[i] = true;
            } else if (warrior_y[i] > screen_y) {
                warrior_alive[i] = false;
                continue;
            }
        } else {
            float feet_y = warrior_y[i] + warrior_height;
            float floor_below = find_floor(level_data, piece_count, current_level, warrior_screen[i],
                                           warrior_x[i], warrior_x[i] + warrior_width, feet_y - 2.0f, feet_y + 4.0f);
            if (floor_below < 0.0f) warrior_on_ground[i] = false;
        }

        if (warrior_screen[i] == 1 && warrior_x[i] <= 0.0f) {
            warrior_alive[i] = false;
        } else if (warrior_x[i] + warrior_width < 0.0f) {
            warrior_screen[i]--;
            warrior_x[i] = (float)(screen_x - warrior_width);
            warrior_on_ground[i] = false;
        } else if (warrior_x[i] > screen_x) {
            if (warrior_screen[i] < max_screens) {
                warrior_screen[i]++;
                warrior_x[i] = 0.0f;
                warrior_on_ground[i] = false;
            } else {
                warrior_alive[i] = false;
            }
        }
    }
}

void display_tribal_warriors(RenderWindow& window, Sprite& warrior_sprite, Texture& warrior_texture,
                             float warrior_x[], float warrior_y[], int warrior_screen[], int warrior_frame[],
                             bool warrior_alive[], const int level_limit, const int frame_w, const int frame_h,
                             const int current_screen, const float warrior_scale) {
    warrior_sprite.setTexture(warrior_texture, false);
    for (int i = 0; i < level_limit; i++) {
        if (!warrior_alive[i] || warrior_screen[i] != current_screen) continue;
        int f = warrior_frame[i] % 5;
        warrior_sprite.setTextureRect(IntRect(f * frame_w, 0, frame_w, frame_h));
        warrior_sprite.setScale(warrior_scale, warrior_scale);
        warrior_sprite.setPosition(warrior_x[i], warrior_y[i]);
        window.draw(warrior_sprite);
    }
}

// ==================== 7. LEAPING FISH (Steep Parabolic Arc: More Y than X + Apex Fireball) ====================
void init_leaping_fish(bool fish_alive[], int fish_hp[], const int max_fish, const int fish_max_hp) {
    for (int i = 0; i < max_fish; i++) {
        fish_alive[i] = false;
        fish_hp[i] = fish_max_hp;
    }
}

void spawn_next_leaping_fish(int& spawned_count, int& spawn_timer, float player_x, int player_width,
                             float fish_x[], float fish_y[], float fish_base_y[], float fish_vx[], float fish_vy[],
                             int fish_screen[], int fish_leap_timer[],
                             bool fish_alive[], bool fish_shot_fired[],
                             int fish_hp[], const int fish_max_hp, const int level_limit,
                             const int fish_width, const int fish_height,
                             const int current_screen, const int max_screens, const int ground_y) {
    if (spawned_count >= level_limit) return;
    if (spawn_timer > 0) { spawn_timer--; return; }

    int i = spawned_count;
    int target_screen = current_screen;
    fish_alive[i] = true;
    fish_hp[i] = fish_max_hp;
    fish_x[i] = spawn_right_of_quinn_x(player_x, player_width, fish_width, current_screen, max_screens, target_screen);
    fish_screen[i] = target_screen;
    fish_base_y[i] = (float)(ground_y + 40);
    fish_y[i] = fish_base_y[i];
    // Steep parabola: strong upward velocity (-21.5f) vs small horizontal drift (-1.4f)
    fish_vx[i] = -1.4f;
    fish_vy[i] = -21.5f;
    fish_leap_timer[i] = 0;
    fish_shot_fired[i] = false;

    spawned_count++;
    spawn_timer = 155;
}

void update_leaping_fish(float fish_x[], float fish_y[], float fish_base_y[], float fish_vx[], float fish_vy[],
                         int fish_screen[], int fish_leap_timer[],
                         bool fish_alive[], bool fish_shot_fired[],
                         const int level_limit, const int fish_width, const int fish_height,
                         const float gravity, const float time_scale,
                         const int max_screens, const int ground_y, float player_x, int current_screen,
                         float fireball_x[], float fireball_y[], float fireball_vx[],
                         int fireball_screen[], bool fireball_active[], bool fireball_from_player[],
                         const int max_fireballs, Sound& explosion_sound) {
    for (int i = 0; i < level_limit; i++) {
        if (!fish_alive[i]) continue;

        if (fish_leap_timer[i] > 0) {
            fish_leap_timer[i]--;
            if (fish_leap_timer[i] == 0) {
                fish_vy[i] = -21.5f;
                fish_vx[i] = (player_x < fish_x[i]) ? -1.4f : 1.4f;
                fish_shot_fired[i] = false;
            }
            continue;
        }

        float prev_vy = fish_vy[i];
        fish_x[i] += fish_vx[i] * time_scale;
        fish_y[i] += fish_vy[i] * time_scale;
        fish_vy[i] += (gravity * 0.78f) * time_scale;

        // Shoot fireball at the top of the parabolic arc (when vertical velocity crosses 0)
        if (!fish_shot_fired[i] && prev_vy < 0.0f && fish_vy[i] >= 0.0f && fish_screen[i] == current_screen) {
            fish_shot_fired[i] = true;
            float dir = (player_x < fish_x[i]) ? -1.0f : 1.0f;
            spawn_fireball(fireball_x, fireball_y, fireball_vx, fireball_screen, fireball_active, fireball_from_player,
                           max_fireballs, fish_x[i] + fish_width * 0.5f, fish_y[i] + fish_height * 0.35f,
                           dir * 8.0f, fish_screen[i], false, explosion_sound);
        }

        // Submerge back below water/ground and prepare next steep parabolic jump
        if (fish_y[i] >= fish_base_y[i] && fish_vy[i] > 0.0f) {
            fish_y[i] = fish_base_y[i];
            fish_vy[i] = 0.0f;
            fish_leap_timer[i] = 45;
        }

        if (fish_x[i] + fish_width < 0.0f) {
            if (fish_screen[i] > 1) { fish_screen[i]--; fish_x[i] = (float)(screen_x - fish_width); }
            else fish_alive[i] = false;
        } else if (fish_x[i] > screen_x) {
            if (fish_screen[i] < max_screens) { fish_screen[i]++; fish_x[i] = 0.0f; }
            else fish_alive[i] = false;
        }
    }
}

void display_leaping_fish(RenderWindow& window, Sprite& fish_sprite, Texture& fish_texture,
                          float fish_x[], float fish_y[], float fish_vy[], int fish_screen[],
                          bool fish_alive[], const int level_limit, const int frame_w, const int frame_h,
                          const int current_screen, const float fish_scale) {
    fish_sprite.setTexture(fish_texture, false);
    for (int i = 0; i < level_limit; i++) {
        if (!fish_alive[i] || fish_screen[i] != current_screen) continue;
        int f = (fish_vy[i] < 0.0f) ? 0 : 1; // Frame 0 jumping up, Frame 1 diving down
        fish_sprite.setTextureRect(IntRect(f * frame_w, 0, frame_w, frame_h));
        fish_sprite.setScale(fish_scale, fish_scale);
        fish_sprite.setPosition(fish_x[i], fish_y[i]);
        window.draw(fish_sprite);
    }
}

// ==================== 8. SHARED FIREBALLS (Green Shooters, Leaping Fish & Quinn's Power) ====================
void init_fireballs(bool fireball_active[], const int max_fireballs) {
    for (int i = 0; i < max_fireballs; i++) fireball_active[i] = false;
}

void spawn_fireball(float fireball_x[], float fireball_y[], float fireball_vx[],
                    int fireball_screen[], bool fireball_active[], bool fireball_from_player[],
                    const int max_fireballs, float sx, float sy, float vx,
                    int screen, bool from_player, Sound& explosion_sound) {
    for (int i = 0; i < max_fireballs; i++) {
        if (!fireball_active[i]) {
            fireball_active[i] = true;
            fireball_from_player[i] = from_player;
            fireball_screen[i] = screen;
            fireball_x[i] = sx;
            fireball_y[i] = sy;
            fireball_vx[i] = vx;
            explosion_sound.play(); // Play explosion.wav on fireball launch
            break;
        }
    }
}

void update_fireballs(float fireball_x[], float fireball_y[], float fireball_vx[],
                      int fireball_screen[], int fireball_frame[], int fireball_anim_timer[],
                      bool fireball_active[], bool fireball_from_player[],
                      const int max_fireballs, const float fb_w, const float fb_h, const float time_scale,
                      const int current_screen,
                      float player_x, float player_y, int player_width, int player_height,
                      int& player_hp, int& player_invuln_timer, int damage_reduction_timer,
                      float leopard_x[], float leopard_y[], int leopard_screen[], bool leopard_alive[], int leopard_hp[], const int max_leopards, int leopard_w, int leopard_h,
                      float shooter_x[], float shooter_y[], int shooter_screen[], bool shooter_alive[], int shooter_hp[], const int max_shooters, int shooter_w, int shooter_h,
                      float warrior_x[], float warrior_y[], int warrior_screen[], bool warrior_alive[], int warrior_hp[], const int max_warriors, int warrior_w, int warrior_h,
                      float fish_x[], float fish_y[], int fish_screen[], bool fish_alive[], int fish_hp[], const int max_fish, int fish_w, int fish_h,
                      float insect_x[], float insect_y[], int insect_screen[], bool insect_alive[], int insect_hp[], const int max_insects, int insect_w, int insect_h,
                      float coin_x[], float coin_y[], float coin_vy[], int coin_screen[], int coin_frame[], int coin_anim_timer[], int coin_pickup_delay[], bool coin_active[], int& coin_next_slot, const int max_coins,
                      float refill_x[], float refill_y[], float refill_vy[], int refill_screen[], int refill_pickup_delay[], bool refill_active[], int& refill_next_slot, const int max_refills,
                      float level_data[][MAX_SCREENS][MAX_PIECES][5], int piece_count[][MAX_SCREENS], int current_level,
                      Sound& hit_sound, Sound& explosion_sound) {
    for (int i = 0; i < max_fireballs; i++) {
        if (!fireball_active[i]) continue;

        if (++fireball_anim_timer[i] >= 4) {
            fireball_anim_timer[i] = 0;
            fireball_frame[i] = (fireball_frame[i] + 1) % 4;
        }

        fireball_x[i] += fireball_vx[i] * time_scale;

        if (fireball_x[i] < 0.0f || fireball_x[i] > screen_x ||
            check_solid_collision(level_data, piece_count, current_level, fireball_screen[i],
                                  fireball_x[i], fireball_x[i] + fb_w, fireball_y[i], fireball_y[i] + fb_h)) {
            fireball_active[i] = false;
            explosion_sound.play();
            continue;
        }

        // Enemy fireball hitting Quinn
        if (!fireball_from_player[i]) {
            if (fireball_screen[i] == current_screen && player_invuln_timer <= 0 &&
                fireball_x[i] < player_x + player_width && fireball_x[i] + fb_w > player_x &&
                fireball_y[i] < player_y + player_height && fireball_y[i] + fb_h > player_y) {
                fireball_active[i] = false;
                int dmg = (damage_reduction_timer > 0) ? 5 : 20;
                player_hp -= dmg;
                player_invuln_timer = 55;
                explosion_sound.play();
            }
            continue;
        }

        // Quinn's Fireball Power hitting enemies (20 HP damage)
        const int fb_dmg = 20;
        for (int l = 0; l < max_leopards && fireball_active[i]; l++) {
            if (leopard_alive[l] && leopard_screen[l] == fireball_screen[i] &&
                fireball_x[i] < leopard_x[l] + leopard_w && fireball_x[i] + fb_w > leopard_x[l] &&
                fireball_y[i] < leopard_y[l] + leopard_h && fireball_y[i] + fb_h > leopard_y[l]) {
                fireball_active[i] = false;
                leopard_hp[l] -= fb_dmg;
                if (leopard_hp[l] <= 0) {
                    leopard_alive[l] = false;
                    spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                               leopard_x[l] + leopard_w * 0.5f, leopard_y[l] + leopard_h * 0.5f, leopard_screen[l]);
                }
                explosion_sound.play();
            }
        }
        for (int s = 0; s < max_shooters && fireball_active[i]; s++) {
            if (shooter_alive[s] && shooter_screen[s] == fireball_screen[i] &&
                fireball_x[i] < shooter_x[s] + shooter_w && fireball_x[i] + fb_w > shooter_x[s] &&
                fireball_y[i] < shooter_y[s] + shooter_h && fireball_y[i] + fb_h > shooter_y[s]) {
                fireball_active[i] = false;
                shooter_hp[s] -= fb_dmg;
                if (shooter_hp[s] <= 0) {
                    shooter_alive[s] = false;
                    spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                               shooter_x[s] + shooter_w * 0.5f, shooter_y[s] + shooter_h * 0.5f, shooter_screen[s]);
                }
                explosion_sound.play();
            }
        }
        for (int w = 0; w < max_warriors && fireball_active[i]; w++) {
            if (warrior_alive[w] && warrior_screen[w] == fireball_screen[i] &&
                fireball_x[i] < warrior_x[w] + warrior_w && fireball_x[i] + fb_w > warrior_x[w] &&
                fireball_y[i] < warrior_y[w] + warrior_h && fireball_y[i] + fb_h > warrior_y[w]) {
                fireball_active[i] = false;
                warrior_hp[w] -= fb_dmg;
                if (warrior_hp[w] <= 0) {
                    warrior_alive[w] = false;
                    spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                               warrior_x[w] + warrior_w * 0.5f, warrior_y[w] + warrior_h * 0.5f, warrior_screen[w]);
                }
                explosion_sound.play();
            }
        }
        for (int f = 0; f < max_fish && fireball_active[i]; f++) {
            if (fish_alive[f] && fish_screen[f] == fireball_screen[i] &&
                fireball_x[i] < fish_x[f] + fish_w && fireball_x[i] + fb_w > fish_x[f] &&
                fireball_y[i] < fish_y[f] + fish_h && fireball_y[i] + fb_h > fish_y[f]) {
                fireball_active[i] = false;
                fish_hp[f] -= fb_dmg;
                if (fish_hp[f] <= 0) {
                    fish_alive[f] = false;
                    // Leaping Fish drops Refill on death
                    spawn_refill(refill_x, refill_y, refill_vy, refill_screen, refill_pickup_delay, refill_active, refill_next_slot, max_refills,
                                 fish_x[f] + fish_w * 0.5f, fish_y[f] + fish_h * 0.5f, fish_screen[f]);
                }
                explosion_sound.play();
            }
        }
        for (int ins = 0; ins < max_insects && fireball_active[i]; ins++) {
            if (insect_alive[ins] && insect_screen[ins] == fireball_screen[i] &&
                fireball_x[i] < insect_x[ins] + insect_w && fireball_x[i] + fb_w > insect_x[ins] &&
                fireball_y[i] < insect_y[ins] + insect_h && fireball_y[i] + fb_h > insect_y[ins]) {
                fireball_active[i] = false;
                insect_hp[ins] -= fb_dmg;
                if (insect_hp[ins] <= 0) {
                    insect_alive[ins] = false;
                    spawn_coin(coin_x, coin_y, coin_vy, coin_screen, coin_frame, coin_anim_timer, coin_pickup_delay, coin_active, coin_next_slot, max_coins,
                               insect_x[ins] + insect_w * 0.5f, insect_y[ins] + insect_h * 0.5f, insect_screen[ins]);
                }
                explosion_sound.play();
            }
        }
    }
}

void display_fireballs(RenderWindow& window, Sprite& fireball_sprite, Texture& fireball_texture,
                       float fireball_x[], float fireball_y[], int fireball_screen[], int fireball_frame[],
                       bool fireball_active[], const int max_fireballs, const int frame_w, const int frame_h,
                       const int current_screen, const float fb_scale) {
    fireball_sprite.setTexture(fireball_texture, false);
    for (int i = 0; i < max_fireballs; i++) {
        if (!fireball_active[i] || fireball_screen[i] != current_screen) continue;
        int f = fireball_frame[i] % 4;
        fireball_sprite.setTextureRect(IntRect(f * frame_w, 0, frame_w, frame_h));
        fireball_sprite.setScale(fb_scale, fb_scale);
        fireball_sprite.setPosition(fireball_x[i], fireball_y[i]);
        window.draw(fireball_sprite);
    }
}