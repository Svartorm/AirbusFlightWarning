# AirbusFlightWarning
Rewrite of a flight warning system using airbus' specification

## Building the application

Run these commands from the repository root with GCC and Make installed.

```sh
make
./build/flight-warning
```

The application reads binary frames from standard input.

## Running the tests

The Criterion suite launches the application and checks:
- That it rejects a short frame 
- That it rejects a frame containing a non-binary character.

The tests also require pkg-config and the Criterion development library
(`libcriterion-dev` on Debian or Ubuntu).

```sh
make test
```

Run the suite again and print line and branch coverage for the application.
Use the `gcov` version that matches GCC.

```sh
make coverage
```

The HTML report requires `gcovr` on your `PATH`. If you use uv, install it
with `uv tool install gcovr`.

```sh
make coverage-html
```

Open `build/coverage-html/index.html` in a browser.

Run `make clean` to remove the binaries, build files, and coverage data
under `build/`.
