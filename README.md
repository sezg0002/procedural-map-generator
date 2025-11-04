
# Procedural Map Generator (C++)

A procedural map generator written in modern **C++17**.  
It produces colored biome maps (ocean, beaches, grasslands, forests, mountains, snow)
using **Perlin noise and fractal Brownian motion (FBM)** with an island-shaped falloff.  
The output is saved as a **PPM** image file.

---

## Project Information

**Made by Harun SEZGIN**  
As part of a university project.  
[LinkedIn – Harun SEZGIN](https://www.linkedin.com/in/harun-sezgin-925a2924b/)

---

## Features
- 2D Perlin noise with fractal Brownian motion (FBM)
- Height and moisture maps with biome classification
- Island-shaped radial falloff for realistic coastlines
- No external dependencies (PPM image writer included)
- Clean and documented code, CMake build system

## Build Instructions

```bash
git clone <your-repository-url> procedural-map-generator
cd procedural-map-generator
cmake -S . -B build
cmake --build build -j
```

## Run Example

```bash
./build/pmg -o map.ppm --w 1024 --h 1024 --seed 1337 --oct 6 --freq 1.6
```

The generated file `map.ppm` can be opened in most image viewers.  
You can also convert it to PNG using ImageMagick:

```bash
magick convert map.ppm map.png
```

## Command Line Options

```
-o, --output   Output PPM file path (required)
--w            Width in pixels (default: 512)
--h            Height in pixels (default: 512)
--seed         Random seed (default: 42)
--oct          FBM octaves (default: 6)
--freq         Base frequency (default: 1.6)
```

## Project Structure

```
.
├── CMakeLists.txt
├── src
│   ├── biome.hpp          # Biome color rules and thresholds
│   ├── generator.hpp      # Map generation logic
│   ├── image_ppm.hpp      # PPM image writer
│   ├── noise.hpp          # Perlin noise + FBM implementation
│   └── main.cpp           # Command-line entry point
```

## License

MIT License — see `LICENSE` for details.
