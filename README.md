<picture>
  <source
    width="100%"
    srcset="./screenshots/blockGame.png"
  />
  <img width="250" src="./screenshots/blockGame.png" />
</picture>

<h1 align="center">SandRain</h1>

<p align="center">A new take on mining and buliding in block like sand terrain</p>

## Features
- mine sand towers
- infinite terrain
- build towers
- create new blocks
- both permanent and falling sand physics

## Gameplay
- place on starter yellow block to generate more sand blocks
- place sand blocks on starter red block to generate permanent blocks(don't fall)
- e to change block

## Building

### Cmake (tested on windows)

```shell
cd build
cmake ..
cmake --build .
cmake ./debug/sand.exe
```

### Build the following libraries before project

- GLAD
- GLM
- GLFW

