# CRandom

<p align="center">
  <a href="https://saadsouilmi.github.io/CRandom/">
    <img src="assets/blog-badge.svg" width="88" height="28" alt="blogpost">
  </a>
</p>

Simple RNG tools for C projects. I generally use this same base for every project, I am a big proponent
of understanding as much as possible how things work. I use components from different codebases, mainly
for now I use [PCG64](https://www.pcg-random.org/index.html) as the main rng. I also use numpy's implementation
for ziggurat.

## Throughput

![Sampling throughput on both benchmark machines](assets/throughput.svg)

- **MacBook Air M4 (arm64)**. 4 performance cores, 6 efficiency cores,
  16 GB of memory, macOS 26.6.2, and Apple Clang 17.0.0.
- **Intel Xeon Gold 6134 (x86-64)**. Two 8-core sockets, 32 logical CPUs,
  Ubuntu 22.04.3 LTS, and GCC 11.4.0. The run was pinned to logical CPU 2.

Both runs used one thread and were built with `-O2 -march=native`. Whiskers
show the mean plus and minus one sample SD across 1,000 batch-average
timings, converted to throughput.


