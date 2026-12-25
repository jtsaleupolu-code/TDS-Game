# Architecture

## BaseLevel

Owns:
- TileMap
- ProjectileManager

Responsibilities:
- Updating world state
- Rendering world entities

### TileMap

Owns:
- Width and Height of map
- Map stored in vector of integers
- TileSet: Holding textures for tilemap
- TileDef: Holding properties of tiles

Responsibilities:
- IsSolid: Checks rectangles against tiles; Collisions
- IsSolidAtWorldPos: Checks the TileDef of an intersecting tile; Collisions
- SetDefaultTileDef: pushes back some default tile definitions
- Loading tile textures
- Rendering tiles

**TileSet**

Owns:
- main Tile texture
- Vector of individual tiles
Responibilities:
- Load tiles
- Render tiles

### ProjectileManager

Owns:
- Vector of projectiles

Responsibilities:
- AddProjectile: adding new projectiles to vector
- Updating projectile positions

## Character

**Abstract class**
Owns:
- transform
- WorldPosition
- TargetAngle
- sprite
- bounds

Responsibilities:
- getters/setters
- virtual updateBounds
- virtual render
- virutal CharacterController


### Player

**Derived from Character**

Owns:
- Speed
- Weapon

Responsibilities:
- Player controller: Overridee
- Rendering Player: Override
- updating player bounds: Override
- getters and setters

### Enemy

**Dervived from Character**

Owns: 
- speed

Responsibilities:
- EnemyController: Update enemy
- Render 


### Weapons

Hierarchy:

Weapon : damage, cooldown, attackSpeed
    
    └─ RangedWeapon : projectileSpeed, magsize, spread
        
        └─ AssualtRifle

RangedWeapon overrides Attack() and uses derived values from AR
RangedWeapon::Attack(): adds a projectile to level using the levels projectileManager


## Camera

Owns:
- Position in world space

Responsibilites:
- Follows a target position, usually player world Position


## To-do list

- Need to create finite state machine for a base class enemy
    
    └─ This includes a follow state, idle state, ... etc

- Need to organise a path finding system
