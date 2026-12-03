#include <cstddef>
#include <deque>
#include <raylib.h>
#include <raymath.h>

namespace {

constexpr Color kGreen = {173, 204, 96, 255};
constexpr Color kDarkGreen = {43, 51, 24, 255};

constexpr int kOffset = 75;
constexpr int kCellSize = 30;
constexpr int kCellCount = 25;
constexpr int kGridSize = kCellSize * kCellCount;
constexpr int kHeight = kGridSize;
constexpr int kWidth = kGridSize;
constexpr int kBorderWidth = 5;
constexpr int kDefaultFontSize = 40;
constexpr int kHintFontSize = 32;
constexpr int kTitleY = 20;
constexpr int kFooterY = kOffset + kHeight + 10;
constexpr int kPanelWidth = 420;
constexpr int kPanelHeight = 220;
constexpr int kGameOverFontSize = 60;
constexpr int kPanelTextFontSize = 32;
constexpr int kPanelHintFontSize = 24;
constexpr int kTargetFps = 60;
constexpr double kMoveIntervalSeconds = 0.2;
constexpr Vector2 kStartDirection = {1, 0};

Vector2 random_cell() {
    const float x = static_cast<float>(GetRandomValue(0, kCellCount - 1));
    const float y = static_cast<float>(GetRandomValue(0, kCellCount - 1));
    return Vector2{x, y};
}

bool contains(const std::deque<Vector2>& cells, Vector2 cell) {
    for (const Vector2& candidate : cells) {
        if (Vector2Equals(candidate, cell)) {
            return true;
        }
    }
    return false;
}

void draw_text_centered(const char* text, int center_x, int y, int font_size, Color color) {
    DrawText(text, center_x - MeasureText(text, font_size) / 2, y, font_size, color);
}

class IntervalTimer final {
  public:
    explicit IntervalTimer(double interval_s) : m_interval_s(interval_s) {}

    bool tick() {
        const double current_time_s = GetTime();
        if (current_time_s - m_last_tick_s >= m_interval_s) {
            m_last_tick_s = current_time_s;
            return true;
        }
        return false;
    }

  private:
    double m_interval_s;
    double m_last_tick_s = 0.0;
};

class Snake final {
  public:
    Snake() { reset(); }
    void draw() const {
        for (const Vector2& segment : m_body) {
            Rectangle rect = Rectangle(kOffset + segment.x * kCellSize, kOffset + segment.y * kCellSize,
                                       (float)kCellSize, (float)kCellSize);
            DrawRectangleRounded(rect, 0.5, 6, kDarkGreen);
        }
    }

    void update() {
        m_direction = m_next_direction;
        m_body.push_front(Vector2Add(m_body[0], m_direction));
        if (m_grow) {
            m_grow = false;
        } else {
            m_body.pop_back();
        }
    }

    void reset() {
        m_body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
        m_direction = kStartDirection;
        m_next_direction = kStartDirection;
        m_grow = false;
    }

    void grow() { m_grow = true; }

    bool hits_tail() const {
        for (std::size_t i = 1; i < m_body.size(); ++i) {
            if (Vector2Equals(m_body[i], m_body.front())) {
                return true;
            }
        }
        return false;
    }

    void turn(Vector2 direction) {
        if (direction.x == -m_direction.x && direction.y == -m_direction.y) {
            return;
        }
        m_next_direction = direction;
    }
    Vector2 head() const { return m_body.front(); }

    const std::deque<Vector2>& body() const { return m_body; }

  private:
    std::deque<Vector2> m_body;
    Vector2 m_direction = kStartDirection;
    Vector2 m_next_direction = kStartDirection;
    bool m_grow = false;
};

class Food final {
  public:
    explicit Food(const std::deque<Vector2>& snake_body) {
        Image image = LoadImage("Graphics/food.png");
        m_texture = LoadTextureFromImage(image);
        UnloadImage(image);
        place(snake_body);
    }

    ~Food() { UnloadTexture(m_texture); }

    void draw() const {
        DrawTexture(m_texture, kOffset + m_position.x * kCellSize, kOffset + m_position.y * kCellSize, WHITE);
    }

    void place(const std::deque<Vector2>& snake_body) {

        do {
            m_position = random_cell();
        } while (contains(snake_body, m_position));
    }

    Vector2 position() const { return m_position; }

  private:
    Texture2D m_texture{};
    Vector2 m_position{};
};

class Game final {
  public:
    Game() : m_food(m_snake.body()) {
        InitAudioDevice();
        m_eat_sound = LoadSound("Sounds/eat.mp3");
        m_wall_sound = LoadSound("Sounds/wall.mp3");
    }

    ~Game() {
        UnloadSound(m_eat_sound);
        UnloadSound(m_wall_sound);
        CloseAudioDevice();
    }

    void handle_input() {
        if (IsKeyPressed(KEY_UP)) {
            m_snake.turn({0, -1});
        }
        if (IsKeyPressed(KEY_DOWN)) {
            m_snake.turn({0, 1});
        }
        if (IsKeyPressed(KEY_LEFT)) {
            m_snake.turn({-1, 0});
        }
        if (IsKeyPressed(KEY_RIGHT)) {
            m_snake.turn({1, 0});
        }
        if (IsKeyPressed(KEY_P)) {
            m_running = false;
        }
        if (IsKeyPressed(KEY_R)) {
            m_running = true;
            m_game_over = false;
        }
    }
    void draw() const {
        const float border = static_cast<float>(kBorderWidth);
        const int right_edge = kOffset + kWidth + border;

        DrawRectangleLinesEx(Rectangle{(float)kOffset - border, (float)kOffset - border, (float)kWidth + 2 * border,
                                       (float)kHeight + 2 * border},
                             kBorderWidth, kDarkGreen);
        DrawText("Retro Snake", kOffset - border, 20, kDefaultFontSize, kDarkGreen);
        const char* high_score_text = TextFormat("High Score: %i", m_high_score);
        DrawText(high_score_text, right_edge - MeasureText(high_score_text, kDefaultFontSize), kTitleY,
                 kDefaultFontSize, kDarkGreen);
        DrawText(TextFormat("Score: %i", m_score), kOffset - border, kOffset + kHeight + 10, kDefaultFontSize,
                 kDarkGreen);

        if (!m_game_over) {
            const char* hint_text = m_running ? "Press P to pause" : "Press R to resume";
            DrawText(hint_text, right_edge - MeasureText(hint_text, kHintFontSize),
                     kFooterY + (kDefaultFontSize - kHintFontSize) / 2, kHintFontSize, kDarkGreen);
        }

        m_food.draw();
        m_snake.draw();

        if (m_game_over) {
            draw_game_over();
        }
    }
    void update() {
        if (!m_running) {
            return;
        }

        m_snake.update();

        if (Vector2Equals(m_snake.head(), m_food.position())) {
            on_food_eaten();
        }

        if (m_snake.head().x < 0 || m_snake.head().x >= kCellCount || m_snake.head().y < 0 ||
            m_snake.head().y >= kCellCount || m_snake.hits_tail()) {
            on_game_over();
        }
    }

  private:
    void on_food_eaten() {

        m_snake.grow();
        m_food.place(m_snake.body());
        m_score++;
        PlaySound(m_eat_sound);
    }
    void on_game_over() {
        m_snake.reset();
        m_food.place(m_snake.body());
        m_running = false;
        m_game_over = true;
        m_score = 0;
        PlaySound(m_wall_sound);
    }

    void draw_game_over() const {
        const int center_x = kOffset + kWidth / 2;
        const int center_y = kOffset + kHeight / 2;
        const int top = center_y - kPanelHeight / 2;

        DrawRectangle(kOffset, kOffset, kWidth, kHeight, Fade(kDarkGreen, 0.6F));

        const Rectangle panel = {static_cast<float>(center_x - kPanelWidth / 2), static_cast<float>(top),
                                 static_cast<float>(kPanelWidth), static_cast<float>(kPanelHeight)};
        DrawRectangleRounded(panel, 0.1F, 8, kGreen);
        DrawRectangleRoundedLinesEx(panel, 0.1F, 8, static_cast<float>(kBorderWidth), kDarkGreen);

        draw_text_centered("GAME OVER", center_x, top + 25, kGameOverFontSize, kDarkGreen);
        draw_text_centered(TextFormat("Score: %i", m_score), center_x, top + 105, kPanelTextFontSize, kDarkGreen);
        draw_text_centered("Press R to play again", center_x, top + 160, kPanelHintFontSize, kDarkGreen);
    }

    Snake m_snake;
    Food m_food;
    bool m_running = true;
    bool m_game_over = false;
    int m_score = 0;
    int m_high_score = 0;
    Sound m_eat_sound{};
    Sound m_wall_sound{};
};

} // namespace

int main() {

    InitWindow(2 * kOffset + kWidth, 2 * kOffset + kHeight, "Retro Snake");
    SetTargetFPS(kTargetFps);

    {
        Game game;
        IntervalTimer move_timer(kMoveIntervalSeconds);

        while (!WindowShouldClose()) {
            game.handle_input();
            if (move_timer.tick()) {
                game.update();
            }

            BeginDrawing();
            ClearBackground(kGreen);
            game.draw();
            EndDrawing();
        }
    }

    CloseWindow();
    return 0;
}