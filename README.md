# Mandelbrot Fractals in C++

I built this to render the Mandelbrot set from scratch in C++, with no image
libraries doing the heavy lifting. It's just the math, written straight out to
greyscale [PGM](https://en.wikipedia.org/wiki/Netpbm#File_formats) files. The
project starts from a bare 2D array class and works its way up to a deep-zoom
renderer and an animated zoom that gets stitched into a GIF.

<p align="center">
  <img src="assets/mandelbrot_zoom.gif" width="480" alt="Animated Mandelbrot zoom">
</p>

## Gallery

| Full set neighbourhood | Deep zoom (Δ = 0.001) | Deep zoom (Δ = 0.002) |
| --- | --- | --- |
| ![](assets/fractal_-0.74_0.1.png) | ![](assets/fractal_-0.74_0.1_zoom0.001.png) | ![](assets/fractal_-0.75_0.1_zoom0.002.png) |

Every render samples a rectangular region of the complex plane. For each pixel
the program iterates `z = z^2 + c` until the magnitude escapes past 2, or until
it hits a max iteration cap. The number of iterations it took to escape becomes
the pixel's greyscale value, and that's what draws out the shape.

## How it's built up

I added one idea at a time so each piece builds on the last:

- **`array2d.cpp`** is an `array2D` class that owns a heap-allocated 2D float
  grid, with `getSize`, `setValue`, `getValue`, and a proper destructor. Every
  later class inherits from this.
- **`pgm_image.{h,cpp}`** is a `PGMImage` class that extends `array2D` and adds
  `writeFile()`, which serialises the grid to an ASCII PGM (`P2`) image.
- **`mandelbrot.{h,cpp}`** brings in a `ComplexNumber` class (`add`, `squared`,
  `abs`) and renders the classic Mandelbrot set over `[-2, 1] x [-1, 1]` into
  `fractal.pgm`.
- **`mandelbrot_deepzoom.{h,cpp}`** does a high-resolution (1000x1000) deep zoom
  into a tiny window near `-0.75 + 0.1i`, with a higher iteration cap so more
  detail shows up.
- **`mandelbrot_animation.{h,cpp}`** renders 25 frames of an exponential zoom
  toward `0.27205 + 0.481i`, one PGM per frame, which is what feeds the GIF at
  the top.

## Build and run

Any C++ compiler works. With `g++`:

```bash
g++ -std=c++11 mandelbrot.cpp -o mandelbrot
./mandelbrot            # writes fractal.pgm

g++ -std=c++11 mandelbrot_deepzoom.cpp -o deepzoom
./deepzoom             # writes fractalEC1.pgm

g++ -std=c++11 mandelbrot_animation.cpp -o animation
./animation            # writes frames/fractal_EC2_0.pgm ... _24.pgm
```

Each program is self-contained and includes its own class implementations, so
just compile whichever one you want to run. The animation writes into the
`frames/` folder, which is already there.

## Making the GIF

The animation program spits out 25 greyscale PGM frames into `frames/`. To turn
those into the GIF, I used [ImageMagick](https://imagemagick.org):

```bash
magick -delay 10 -loop 0 frames/fractal_EC2_%d.pgm[0-24] assets/mandelbrot_zoom.gif
```

FFmpeg works too if you'd rather use that:

```bash
ffmpeg -framerate 12 -i frames/fractal_EC2_%d.pgm assets/mandelbrot_zoom.gif
```

The trick behind the smooth zoom is that the window shrinks by the same ratio
every frame (`half = 2 * (0.00005/2)^t`). Because the shrink is exponential
rather than linear, you get that accelerating "falling into the fractal" feel.

## Viewing PGM files

PGM is a plain-text image format. Most viewers open them directly (GIMP,
IrfanView, macOS Preview), or you can convert one with
`magick fractal.pgm fractal.png`.

## Repository layout

```
mandelbrot-fractals/
├── array2d.cpp                 # 2D float grid class
├── pgm_image.{h,cpp}           # PGM image writer (extends array2D)
├── mandelbrot.{h,cpp}          # Mandelbrot set renderer + ComplexNumber
├── mandelbrot_deepzoom.{h,cpp} # high-res deep zoom
├── mandelbrot_animation.{h,cpp}# 25-frame animated zoom
├── frames/                     # generated animation frames (git-ignored)
├── assets/                     # showcase GIF + hero renders
├── .gitignore
├── LICENSE
└── README.md
```

## License

MIT. See [LICENSE](LICENSE).
