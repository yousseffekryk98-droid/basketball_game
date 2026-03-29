#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <algorithm>
#include <cstdlib>

// ============================================
// Constants
// ============================================
constexpr int CANVAS_WIDTH = 680;
constexpr int CANVAS_HEIGHT = 360;

constexpr float GRAVITY = 0.42f;
constexpr float AIR_RESISTANCE = 0.022f;
constexpr float GAME_DURATION = 60.0f; // seconds

// Hoop properties
struct Hoop {
  float x = 570.0f;
  float y = 150.0f;
  float radius = 20.0f;
};

struct Backboard {
  float x = 618.0f;
  float y = 110.0f;
  float width = 8.0f;
  float height = 70.0f;
};

// ============================================
// Math Utilities
// ============================================
class Vec2 {
public:
  float x, y;

  Vec2() : x(0.0f), y(0.0f) {}
  Vec2(float x, float y) : x(x), y(y) {}

  Vec2 operator+(const Vec2& v) const {
    return Vec2(x + v.x, y + v.y);
  }

  Vec2 operator-(const Vec2& v) const {
    return Vec2(x - v.x, y - v.y);
  }

  Vec2 operator*(float scalar) const {
    return Vec2(x * scalar, y * scalar);
  }

  float dot(const Vec2& v) const {
    return x * v.x + y * v.y;
  }

  float length() const {
    return std::sqrt(x * x + y * y);
  }

  Vec2 normalized() const {
    float len = length();
    if (len == 0.0f) return Vec2(0.0f, 0.0f);
    return Vec2(x / len, y / len);
  }
};

class RandomGenerator {
private:
  std::random_device rd;
  std::mt19937 gen;
  std::uniform_real_distribution<float> dis;

public:
  RandomGenerator() : gen(rd()), dis(0.0f, 1.0f) {}

  float random() {
    return dis(gen);
  }

  float random(float min, float max) {
    return min + (max - min) * random();
  }

  int randomInt(int min, int max) {
    return min + static_cast<int>(random() * (max - min));
  }
};

// ============================================
// Ball Physics
// ============================================
struct Ball {
  Vec2 position;
  Vec2 velocity;
  float radius;
  float spin;

  Ball() : radius(0.0f), spin(0.0f) {}

  Ball(float x, float y, float r)
    : position(x, y), radius(r), spin(0.0f) {}

  void update(float dt) {
    velocity.y += GRAVITY * dt;
    position.x += velocity.x * dt;
    position.y += velocity.y * dt;
    spin += velocity.x * 0.04f;
  }

  void reset(float x, float y) {
    position.x = x;
    position.y = y;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    spin = 0.0f;
  }

  bool isOutOfBounds() const {
    return position.y > CANVAS_HEIGHT + 30 ||
           position.x > CANVAS_WIDTH + 30;
  }
};

// ============================================
// Collision Detection
// ============================================
class CollisionDetector {
public:
  static bool checkHoop(const Ball& ball, const Hoop& hoop,
                       float prevY) {
    const float rim_left = hoop.x - hoop.radius;
    const float rim_right = hoop.x + hoop.radius;

    if (prevY <= hoop.y && ball.position.y >= hoop.y) {
      if (ball.position.x > rim_left + ball.radius * 0.3f &&
          ball.position.x < rim_right - ball.radius * 0.3f) {
        return true;
      }
    }
    return false;
  }

  static bool isNearBall(const Vec2& pos, const Ball& ball,
                        float grabDistance) {
    const Vec2 diff = pos - ball.position;
    const float distSq = diff.dot(diff);
    const float radiusSq = grabDistance * grabDistance;
    return distSq < radiusSq;
  }
};

// ============================================
// Particle System
// ============================================
struct Particle {
  Vec2 position;
  Vec2 velocity;
  float life;

  Particle(float x, float y) : position(x, y), life(1.0f) {}
};

class ParticleSystem {
private:
  std::vector<Particle> particles;
  RandomGenerator rng;

public:
  void spawn(float x, float y, int count = 18) {
    for (int i = 0; i < count; ++i) {
      const float angle = rng.random() * 2.0f * 3.14159265f;
      const float speed = 1.5f + rng.random() * 3.0f;
      Particle p(x, y);
      p.velocity.x = std::cos(angle) * speed;
      p.velocity.y = std::sin(angle) * speed - 1.0f;
      particles.push_back(p);
    }
  }

  void update(float dt) {
    for (auto& p : particles) {
      p.position.x += p.velocity.x * dt;
      p.position.y += p.velocity.y * dt;
      p.velocity.y += 0.12f * dt;
      p.life -= 0.04f * dt;
    }

    particles.erase(
      std::remove_if(particles.begin(), particles.end(),
                    [](const Particle& p) { return p.life <= 0.0f; }),
      particles.end());
  }

  void reset() { particles.clear(); }

  const std::vector<Particle>& getParticles() const {
    return particles;
  }
};

// ============================================
// Game State
// ============================================
enum class GameStatus {
  IDLE,
  PLAYING,
  PAUSED,
  ENDED
};

class GameState {
public:
  GameStatus status = GameStatus::IDLE;
  int playerScore = 0;
  int cpuScore = 0;
  float timeLeft = GAME_DURATION;
  bool ballInFlight = false;
  bool ballScored = false;

  void reset() {
    status = GameStatus::PLAYING;
    playerScore = 0;
    cpuScore = 0;
    timeLeft = GAME_DURATION;
    ballInFlight = false;
    ballScored = false;
  }

  void incrementPlayerScore() { playerScore++; }

  void incrementCpuScore() { cpuScore++; }

  void decrementTime(float dt) { timeLeft -= dt; }
};

// ============================================
// CPU AI
// ============================================
class CpuAI {
private:
  std::vector<Ball> balls;
  float spawnTimer = 0.0f;
  float spawnInterval = 80.0f;
  RandomGenerator rng;
  Hoop hoop;

public:
  void update(float dt, GameState& gameState) {
    if (gameState.status != GameStatus::PLAYING) return;

    spawnTimer += dt;
    if (spawnTimer >= spawnInterval) {
      spawnTimer = 0.0f;
      spawnInterval = rng.random(90.0f, 150.0f);
      spawnCpuBall();
    }

    for (auto& ball : balls) {
      const float prevY = ball.position.y;
      ball.update(dt);

      if (CollisionDetector::checkHoop(ball, hoop, prevY)) {
        gameState.incrementCpuScore();
      }
    }

    balls.erase(
      std::remove_if(balls.begin(), balls.end(),
                    [](const Ball& b) { return b.isOutOfBounds(); }),
      balls.end());
  }

  void spawnCpuBall() {
    const float startX = rng.random(80.0f, 180.0f);
    const float startY = rng.random(240.0f, 280.0f);
    const float dist = hoop.x - startX;
    const float randomness = (rng.random() - 0.5f) * 0.3f;

    Ball ball(startX, startY, 14.0f);
    ball.velocity.x = dist * AIR_RESISTANCE +
                      randomness * dist * 0.015f;
    ball.velocity.y = -9.5f - rng.random() * 2.5f +
                      randomness * 3.0f;

    balls.push_back(ball);
  }

  void reset() { balls.clear(); }

  const std::vector<Ball>& getBalls() const { return balls; }
};

// ============================================
// Player Input
// ============================================
class InputManager {
public:
  Vec2 dragStart;
  Vec2 dragCur;
  bool isDragging = false;
  float powerPct = 0.0f;

  void startDrag(const Vec2& pos, const Ball& playerBall) {
    const Vec2 diff = pos - playerBall.position;
    const float distSq = diff.dot(diff);
    const float grabRadiusSq = 28.0f * 28.0f; // ball radius + 10

    if (distSq < grabRadiusSq) {
      isDragging = true;
      dragStart = playerBall.position;
      dragCur = pos;
    }
  }

  void updateDrag(const Vec2& pos) {
    if (!isDragging) return;
    dragCur = pos;

    const Vec2 diff = dragStart - dragCur;
    const float dist = diff.length();
    powerPct = std::min(1.0f, dist / 120.0f);
  }

  bool endDrag(Ball& playerBall, GameState& gameState) {
    if (!isDragging) return false;
    isDragging = false;

    const Vec2 diff = dragStart - dragCur;
    const float dist = diff.length();

    if (dist < 5.0f) {
      powerPct = 0.0f;
      return false;
    }

    const float power = std::min(dist / 120.0f, 1.0f);
    const float multiplier = 0.22f * power * (1.0f + power * 0.5f);

    playerBall.velocity.x = diff.x * multiplier;
    playerBall.velocity.y = diff.y * multiplier;
    playerBall.spin = playerBall.velocity.x * 0.3f;

    gameState.ballInFlight = true;
    gameState.ballScored = false;
    powerPct = 0.0f;

    return true;
  }

  void cancel() {
    isDragging = false;
    powerPct = 0.0f;
  }
};

// ============================================
// Main Game Engine
// ============================================
class BasketballGame {
private:
  Ball playerBall;
  Hoop hoop;
  GameState gameState;
  InputManager inputManager;
  CpuAI cpuAI;
  ParticleSystem particles;
  RandomGenerator rng;

public:
  BasketballGame()
    : playerBall(100.0f, 270.0f, 18.0f) {
    resetPlayerBall();
  }

  void resetPlayerBall() {
    playerBall.reset(
      rng.random(100.0f, 160.0f),
      rng.random(250.0f, 280.0f));
  }

  void startGame() {
    gameState.reset();
    resetPlayerBall();
    cpuAI.reset();
    particles.reset();

    std::cout << "Game Started! Score: Player 0 - CPU 0\n";
    std::cout << "Time: " << gameState.timeLeft << " seconds\n";
  }

  void update(float dt) {
    if (gameState.status != GameStatus::PLAYING) return;

    // Update CPU AI
    cpuAI.update(dt, gameState);

    // Update player ball
    if (gameState.ballInFlight) {
      const float prevY = playerBall.position.y;
      playerBall.update(dt);

      if (!gameState.ballScored &&
          CollisionDetector::checkHoop(playerBall, hoop, prevY)) {
        gameState.ballScored = true;
        gameState.incrementPlayerScore();
        particles.spawn(playerBall.position.x,
                       playerBall.position.y);
        std::cout << "Score! Player: " << gameState.playerScore
                 << " CPU: " << gameState.cpuScore << "\n";
      }

      if (playerBall.isOutOfBounds()) {
        if (!gameState.ballScored) {
          std::cout << "Miss!\n";
        }
        gameState.ballInFlight = false;
        resetPlayerBall();
      }
    }

    // Update particles
    particles.update(dt);

    // Update time
    gameState.decrementTime(dt);
    if (gameState.timeLeft <= 0.0f) {
      endGame();
    }
  }

  void endGame() {
    gameState.status = GameStatus::ENDED;

    std::cout << "\n=== Game Over ===\n";
    std::cout << "Final Score - You: " << gameState.playerScore
             << " CPU: " << gameState.cpuScore << "\n";

    if (gameState.playerScore > gameState.cpuScore) {
      std::cout << "You Win! 🏆\n";
    } else if (gameState.playerScore < gameState.cpuScore) {
      std::cout << "CPU Wins!\n";
    } else {
      std::cout << "It's a Tie!\n";
    }
    std::cout << "================\n\n";
  }

  void processInput(const std::string& command) {
    if (command == "shoot" && !gameState.ballInFlight) {
      if (inputManager.isDragging) {
        inputManager.endDrag(playerBall, gameState);
      }
    } else if (command == "drag") {
      Vec2 mockPos(rng.random(0, CANVAS_WIDTH),
                  rng.random(0, CANVAS_HEIGHT));
      inputManager.startDrag(mockPos, playerBall);
    }
  }

  void displayStats() const {
    std::cout << "--- Current Stats ---\n";
    std::cout << "Player Score: " << gameState.playerScore << "\n";
    std::cout << "CPU Score: " << gameState.cpuScore << "\n";
    std::cout << "Time Left: " << gameState.timeLeft << " seconds\n";
    std::cout << "Ball In Flight: " << (gameState.ballInFlight ? "Yes" : "No")
             << "\n";
    std::cout << "Ball Position: (" << playerBall.position.x << ", "
             << playerBall.position.y << ")\n";
    std::cout << "CPU Balls: " << cpuAI.getBalls().size() << "\n";
    std::cout << "Particles: " << particles.getParticles().size() << "\n";
    std::cout << "---------------------\n\n";
  }

  GameStatus getStatus() const { return gameState.status; }

  const GameState& getGameState() const { return gameState; }
};

// ============================================
// Main Program
// ============================================
int main() {
  std::cout << "=== Basketball Game (Console Version) ===\n\n";

  BasketballGame game;

  std::cout << "Commands:\n";
  std::cout << "  'start' - Start a new game\n";
  std::cout << "  'stats' - Display current game statistics\n";
  std::cout << "  'quit'  - Exit the game\n\n";

  std::string command;
  bool gameRunning = true;

  while (gameRunning) {
    std::cout << "> ";
    std::getline(std::cin, command);

    if (command == "quit") {
      gameRunning = false;
      std::cout << "Thanks for playing!\n";
    } else if (command == "start") {
      game.startGame();

      // Simulate game loop for 10 frames
      for (int i = 0; i < 10; ++i) {
        game.update(0.1f);
        if (i % 3 == 0) {
          game.displayStats();
        }
      }
    } else if (command == "stats") {
      game.displayStats();
    } else if (!command.empty()) {
      std::cout << "Unknown command. Try 'start', 'stats', or 'quit'.\n";
    }
  }

  return 0;
}
