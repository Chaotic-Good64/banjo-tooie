# Banjo-Tooie decomp

Fork of [Mr-Wiseguy/banjo-tooie](https://github.com/Mr-Wiseguy/banjo-tooie), finished up with AI. Builds a matching (uncompressed) US 1.0 ROM.

About 93% of the functions have names, worked out from what the code does. They're not Rare's originals, and a few may be off. Most are also in `names.csv` if you want them for something else.

Bring your own ROM. PC port: [banjo-tooie-pc](https://github.com/Chaotic-Good64/banjo-tooie-pc)

## Setup

- Clone this repo recursively with git.
  - If you've already cloned, then init submodules recursively instead.
  - `git submodule update --init --recursive`
- Install packages for the C++ libraries fmtlib and toml11.
  - Ubuntu: `sudo apt install libfmt-dev libtoml11-dev gcc-mips-linux-gnu`
- Install pip requirements for splat.
  - `python3 -m pip install -r tools/splat/requirements.txt`
- Install pip requirements for this project.
  - `python3 -m pip install -r tools/requirements.txt`
- Place a copy of Banjo Tooie NTSC-U (SHA1 = af1a89e12b638b8d82cc4c085c8e01d4cba03fb3) in this folder and name it `baserom.us.z64`.
- Run `make setup` to decompress the rom and split it.
- Run `make` (with an optional job count) to build the rom.
