# bitlab

Small educational CLI for bit masks, shifts, binary output and endianness.

## Features

- Binary formatting
- set/clear/test bits
- safe shift bounds
- host endianness report.

## Requirements

C11 compiler and CMake 3.16+.

## Installation

```sh
cmake -S . -B build
cmake --build build
```

## Usage

```sh
bitlab --help
bitlab inspect 42
```

## License

MIT. See [LICENSE](LICENSE).

## Author

Astafofo: [GitHub](https://github.com/astafofo)
