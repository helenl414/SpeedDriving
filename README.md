# Speed Driving
A 3D arcade game in C++ and Raylib: drive a car around an arena, collect every gem as fast as you can, and beat your best time.

![Gameplay](docs/gameplay.gif)

Built with: C++17, Raylib, CMake

## Features
* Driving a car around a 3D arena
* Third-person camera following the car's movement
* A timer starting on first key press
* Gems that spin and disappear when collected
* Collision using the car’s rotated box
* An end screen with your time, best time and a restart

## Controls
* Arrow keys to drive and steer (↑ drive forwards, ↓ reverse, ← turn left, → turn right)
* R to restart after completing a game

## Build and Run
Requirements: CMake 3.20 or newer, a C++17 compiler, and Git (CMake downloads Raylib from Git)

```
git clone https://github.com/helenl414/SpeedDriving.git
cd SpeedDriving
cmake -S . -B build
cmake --build build
```
   
First build is expected to take a few minutes as it needs to download and compile Raylib.

Tested on Windows with CLion.

## Maths used
### Driving direction
Delta time (the time since the last frame) has been used across calculations to ensure that the movement is the same speed whatever the frame rate is.

#### Steering changes the yaw
The rotation angle (yaw) is set to 0.0 radians at the beginning of the game.
The product of the car's turning speed (radians per second) and delta time is:
* Added to the current value of yaw when left arrow is pressed;
* Subtracted when right arrow is pressed

#### Calculating the forward motion
As the car's yaw is measured from the +z axis, a forward vector is calculated by (sin(yaw), 0, cos(yaw)). For any angle, (sin(yaw), cos(yaw)) is a point on a circle of radius 1 so the vector always has a length of 1. Multiplying it by speed and delta time moves the car exactly that distance, whatever its angle is. 

The y component is 0, as the car is moving on a flat surface and its turning only rotates around the vertical (y) axis.

|   | When yaw = 0 | When yaw = π/2 |
| ------ | ------ | ------ |
| Car direction  | +z | +x |
| Movement along z | cos(0) = 1 (all) | cos(π/2) = 0 (none) |
| Movement along x | sin(0) = 0 (none) | sin(π/2) = 1 (all) |

Driving forward always moves the car with the same distance, and the yaw decides how that distance is split between x and z.

#### Calculating the car's new position
The x and z values of the forward vector are multiplied by the car's speed (units per second) and delta time.
The result is:
* Added to the car's position, when the forward arrow is pressed;
* Subtracted, when the backward arrow is pressed

### Follow camera
A fixed upward distance of 3.0 and backward distance of 8.0 are chosen to ensure the whole car stays in view.
The camera always looks at a point 0.5 above the car's centre.

The camera uses the same function as the car to get the forward vector, so that they always agree on which way is forward.  
It sits behind the car by going backwards along the forward vector, and above it by a fixed height.
```cpp
camera.position = Vector3(
        carPosition.x - forward.x * backward_distance,
        carPosition.y + upward_distance,
        carPosition.z - forward.z * backward_distance
);
```
As the forward vector changes with the yaw, it allows the camera swings round to stay behind the car when it turns.  
The camera's height does not depend on the yaw, so it does not need the forward vector.

### Collision
A rel vector is used to store the x and z offsets between a gem and the car.
The y offset is ignored as the gem is expected to spawn in the car's reachable height.

```cpp
Vector3 rel = {0.0f, 0.0f, 0.0f};
rel.x = gem.x - car.x;
rel.z = gem.z - car.z;
```

Both the forward and sideway vector are taken into account to make sure that the car has actually hit the gem.
The sideway vector is calculated by (cos(yaw), 0, -sin(yaw)) and is perpendicular to forward, so their dot product is 0.
Their values are retrieved from the car's getForward() and getSideway() function, so that they are consistent with the car's forward and sideway direction.

The dot products of rel and forward/sideway vectors return how far ahead or behind the car the gem is; and how far it is to the side. Using them together allows the gem to be placed in the car's own frame, as if the car were not rotated. As a result, the hit box turns with the car. Absolute values are used as the gem can be ahead or behind, left or right, while the box is symmetric.

The absolute hitting limits:

| Along | Across |
| -- | -- |
| Car's length/2 + gem's outer radius | Car's width/2 + gem's outer radius |

```cpp
if (along < along_limit && across < across_limit)
    return true;
else
    return false;
```

Only when both dot products are within their corresponding limit, a hit will be decided and the gem disappears.


## Project structure
```
SpeedDriving
├── CMakeLists.txt
├── src
│   ├── camera_controller.cpp / .h
│   ├── car.cpp / .h
│   ├── checkpoints.cpp / .h
│   └── main.cpp
└── .gitignore
```
Both the camera and checkpoints have car.h included to allow the usage of the car's forward and sideway vectors.

## Limitations and next steps
### Limitations
* The car only moves on flat ground, with no acceleration or friction
* The camera follows rigidly
* The gem is treated as a circle added to the car's rectangle, so the hit area's corners are slightly generous
* Best time is not saved between runs

### Next steps
* Smoothing the camera with interpolation
* Allowing the player to zoom in and out with the camera
* Adding acceleration and friction to the car
* Adding obstacles
* Saving the best time to a file
* Integrating a real car model to the current car rectangle


## What I learned


## Credits
Raylib (https://www.raylib.com)

Camera was started developing from Raylib's core_3d_camera_free example.

All shapes are drawn with Raylib's built-in shapes.
