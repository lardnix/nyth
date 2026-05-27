# Nyth

A modern C++23 OpenGL renderer built from scratch &mdash; documented publicly as it evolves from a simple forward renderer to a full-featured real-time rendering pipeline.

## Roadmap

- [x] OpenGL context and window with GLFW
- [x] First triangle
- [ ] Forward renderer with Phong lighting
- [ ] Point, directional, and spot lights
- [ ] Deferred rendering
- [ ] Forward+ rendering
- [ ] PBR materials (Cook-Torrance, Lambert)
- [ ] SSAO
- [ ] FXAA
- [ ] Shadow mapping
- [ ] Bloom and post-processing

## Built With

- C++23
- OpenGL 4.6 Core Profile
- GLFW
- CMake

## Building

```bash
cmake -B build
cmake --build build
./build/nyth
```

## Documentation

The entire development process is documented in detail at **[my personal blog](https://lardnix.vercel.app/)** &mdash; every technical decision, implementation breakdown, and lesson learned is written up as the project evolves.

Follow the build in public on **X: [@lardnix](https://x.com/lardnix)**.

## License

MIT
