# Falling Sand

Sand in the Windows console. Every second and a half a circle appears somewhere and swaps sand for air, and the grains above fall into place.

![Sand falling in the console](docs/media/preview.webp)

**C · Windows console · September 2022** · [Download for Windows](../../releases/tag/windows-build)

There is nothing to press, just watch. `@` is sand and `.` is air, on a 50×50 grid.

- [`main.c`](main.c#L24-L33): all of the gravity, in ten lines. It goes from the bottom up, so each grain falls one row at a time.
- [`main.c`](main.c#L51-L74): the circles. They flip whatever they touch, so they dig holes in sand and drop new sand from the air.

To build it, open a Visual Studio developer prompt and run `cl main.c vector_2_float.c vector_2_size.c`.

---

[How this repository was put together](docs/HISTORY.md)
