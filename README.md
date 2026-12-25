# SAA PHENIOX CLOTHES

SAA PHENIOX CLOTHES is a desktop application that I am building to make clothing creation easier for game developers, especially those working with Unreal Engine 5 and MetaHumans.

## Why I made this

While developing my open-world game, XO — Conquer Country, I realised how difficult it was to create custom clothes for characters. Many existing clothing tools and assets are expensive, especially for indie game developers.

So I decided to build my own clothing creation tool using C++ and Qt instead.

## Features

- Built-in clothing presets
- Shirts, T-shirts, jackets and sweaters
- Tactical vest and boots
- 3D clothing preview
- Customisable clothing colours
- Procedural garment generation
- Desktop graphical user interface

## Technologies used

- C++
- Qt 6
- Qt Widgets
- CMake
- CLion

## What was hard to build?

The hardest part was generating clothing using C++ without relying entirely on external 3D models.

My initial clothes looked like flat cardboard cutouts. I worked on improving their shape, depth, fabric folds and overall appearance.

I also faced several problems with Qt dependencies, rendering, CMake configuration and compilation errors.

## How to run

1. Clone this repository.
2. Install Qt 6 and a compatible C++ compiler.
3. Open the project in CLion or another CMake-compatible IDE.
4. Configure CMake with your Qt installation.
5. Build and run the application.

## What I want to add next

- More realistic fabric folds and textures
- DirectX rendering
- More clothing presets
- Adjustable garment dimensions
- MetaHuman compatibility
- FBX and OBJ export
- Unreal Engine 5 integration

## Project status

This project is currently under development. The clothing generation and rendering systems are still being improved.

## About

Developed by A205 under SAA PHENIOX Studios.

Built for Hack Club BattleTown and inspired by the challenges I faced while developing my own game.
