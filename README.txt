NEON COAST — SECRET ROCKET ESCAPE EDITION
Fan-made GTA VI-inspired open-world browser game.

FILES
- Neon_Coast_Secret_Rocket_Escape.html : standalone game; the C++ WebAssembly module is embedded.
- neon_coast_core.cpp                  : C++ physics-core source.
- neon_coast_core.wasm                 : compiled WebAssembly physics module.

HOW TO PLAY
1. Open Neon_Coast_Secret_Rocket_Escape.html in a current version of Chrome or Edge.
2. Start the game. Use WASD or arrow keys to move, Shift to sprint, and E to interact.
3. Find the purple T marker on the minimap. It points to a small control panel in a city park.
4. Stand beside the panel and press E. The underground hatch opens.
5. Press E again while still beside the hatch to enter. A short tunnel transit animation leads to the hidden launch facility.
6. Walk toward the rocket and press E when close to board.
7. Hold W to launch and climb. Continue until the space-victory screen appears.

ALTERNATE ENDING
The original island-airplane/city-lights ending remains available. The secret rocket route is an optional second ending and can be found from the main city map.

CONTROLS
- On foot: WASD / arrows; Shift to sprint; E to interact.
- Rocket: Hold W to launch and climb.
- Restart: Use PLAY AGAIN after either victory ending.

NOTES
- The game is a hybrid: JavaScript/WebGL handles game presentation and world systems; C++ compiled to WebAssembly provides the existing vehicle-collision physics core.
- The HTML file is self-contained and embeds the Wasm module, so no local server is required for normal play.
- Full browser gameplay should be tested on the target computer. Static JavaScript syntax and WebAssembly validation were checked when this project was packaged.
