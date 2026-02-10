# Space Impact  
**Author:** Recreation done by Manel Palacín 

## Overview  
Space Impact is a 2D arcade-style shooter inspired by the classic space combat game from Nokia phones. The player controls a spaceship, avoids enemy fire, and defeats waves of enemies culminating in a boss encounter.

## How to Run  
1. From the root directory, navigate to the `bin/` folder.  
2. Open either the `Debug` or `Release` directory.  
3. Launch `space_impact.exe`.

## Controls  
- **WASD** — Move the spaceship  
- **Spacebar** — Shoot  

## Gameplay  
The goal is to survive incoming enemy waves while avoiding collisions and projectiles. After a fixed number of enemies are defeated, a boss enemy spawns. The game ends when the player is destroyed.

## Architecture and Code Structure  

### Core Systems  

#### GameManager  
Entry point for the application. Initializes the game and audio systems and sets the initial scene (`LogoScene`). Implemented as a singleton to ensure a single global instance.

#### SceneManager  
Handles scene transitions and manages update and draw calls for the active scene. Implemented as a singleton.

#### Scene (base class)  
Defines shared functionality for all scenes:
- `EnterScene()`  
- `UpdateScene()`  
- `DrawScene()`  
- `ExitScene()`  

Derived scenes include:
- `LogoScene`  
- `TitleScene`  
- `GameplayScene`  

Scenes are instantiated when activated and destroyed when replaced, allowing for controlled loading and unloading of resources.

#### AudioManager  
Manages sound loading, unloading, and playback. Implemented as a singleton.  
Audio playback is currently handled through a centralized control structure and can be extended in the future for greater flexibility.

### Gameplay Entities  

#### Player  
Handles user input, movement, and shooting (via the `IShooter` interface).  
Responsible for collision detection with enemies and health management.

#### EnemyManager  
Manages enemy creation and removal using a `std::vector`.  
Updates, renders, and processes collisions for all active enemies. Implemented as a singleton.

#### ProjectileManager  
Manages projectile lifecycle using a `std::vector`.  
Updates movement, rendering, and collision checks for projectiles. Implemented as a singleton.

#### Enemy (base class)  
Base class for all enemy types (e.g., `Enemy1`, `Enemy2`, `Boss1`).  
Implements core behavior such as movement (`Update()`) and rendering (`Draw()`).

## Notes  
- Scene-based architecture is used to isolate gameplay states and manage resource lifetimes cleanly.  
- Dynamic allocation is used for scene and entity instancing where lifetime management requires it.  
- The codebase is structured to be modular and extensible for additional enemy types, scenes, and mechanics.

## AI Tool Usage  
ChatGPT was used selectively for debugging complex issues and for assistance with container manipulation patterns (e.g., removing elements from `std::vector`).  
All game logic, architecture, and implementation decisions are original.
