# Basketball Game

A clean, well-organized basketball game available in both **JavaScript** and **C++** versions.

## Files

### `basketball_game_clean.html`
Clean refactored JavaScript version with modular architecture:
- **Separated Concerns**: Game logic split into logical modules
- **Object-Oriented**: Uses manager objects for different systems
- **Well-Documented**: Clear comments explaining each section
- **Modules**:
  - `ballPhysics` - Physics calculations for ball movement
  - `gameState` - Global game state management
  - `inputManager` - Handles player input and drag mechanics
  - `uiManager` - UI updates (score, timer, messages)
  - `renderer` - All rendering logic
  - `cpuAI` - CPU opponent AI
  - `particles` - Particle effects system
  - `gameManager` - Main game loop and orchestration

### `basketball_game.cpp`
C++ console version with professional architecture:
- **Object-Oriented Design**: Classes for Ball, GameState, AI, etc.
- **Reusable Components**: Vector math, random generation, collision detection
- **Clean Code**: Proper encapsulation and separation of concerns
- **Classes**:
  - `Vec2` - 2D vector math utilities
  - `RandomGenerator` - Seeded pseudorandom number generation
  - `Ball` - Ball physics and state
  - `CollisionDetector` - Collision detection logic
  - `ParticleSystem` - Particle effect management
  - `GameState` - Core game state
  - `CpuAI` - CPU opponent implementation
  - `InputManager` - Player input handling
  - `BasketballGame` - Main game engine

## Features

### JavaScript Version
✅ Interactive drag-and-shoot mechanics  
✅ CPU opponent with realistic basketball AI  
✅ Power bar for shot strength visualization  
✅ Particle effects on scoring  
✅ Realistic physics and gravity  
✅ Smooth animations at 60 FPS  
✅ Fully responsive design  
✅ Touch support for mobile devices  

### C++ Version
✅ Complete game engine logic  
✅ Physics simulation  
✅ AI opponent system  
✅ Particle system  
✅ Console interface for testing  
✅ Professional code structure  

## How to Use

### JavaScript (Web)
1. Open `basketball_game_clean.html` in any modern web browser
2. Click "New Game" to start
3. Click and drag the ball backward to aim
4. Release to shoot
5. Try to score more than the CPU in 60 seconds

### C++ (Console)
1. Compile: `g++ -std=c++17 basketball_game.cpp -o basketball_game`
2. Run: `./basketball_game`
3. Enter commands:
   - `start` - Begin a game
   - `stats` - View current statistics
   - `quit` - Exit

## Code Organization Improvements

### Cleaner Code Principles Applied:
1. **Single Responsibility** - Each module handles one concern
2. **DRY (Don't Repeat Yourself)** - Common logic extracted to utilities
3. **Descriptive Naming** - Clear variable and function names
4. **Modular Functions** - Small, focused functions
5. **Comments** - Headers explain each section's purpose
6. **Constants** - Magic numbers replaced with named constants
7. **Error Handling** - Input validation and boundary checks
8. **Type Safety** - Strong typing in C++ version
9. **Immutability** - State changes tracked explicitly
10. **Separation of Concerns** - Rendering, logic, state kept separate

## Game Mechanics

- **Player Ball**: Click and drag to aim, release to shoot
- **CPU AI**: Shoots automatically at intervals with varying accuracy
- **Scoring**: First ball to go through hoop scores points
- **Physics**: Realistic gravity and ball spin
- **Time Limit**: 60 seconds per game
- **Power Bar**: Shows shot power based on drag distance

## Building Requirements

### JavaScript
- Modern web browser (Chrome, Firefox, Safari, Edge)
- No dependencies

### C++
- C++17 compatible compiler
- Standard library only
- No external dependencies

## Performance

- **JavaScript**: 60 FPS target using requestAnimationFrame
- **C++**: Instant calculations (console-based, no graphics)
- Both versions use delta-time for frame-rate independent physics

## Future Enhancements

Potential improvements for both versions:
- [ ] Multiplayer mode
- [ ] Different difficulty levels
- [ ] Hoop animation effects
- [ ] Sound effects
- [ ] Leaderboard system
- [ ] Different game modes

## License

Open source - Feel free to modify and use!
