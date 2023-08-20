<h1 align="center">program</h1>

<div align="center">
    <strong>The program for RP2040</strong>
</div>

<br/>

<div align="center">
    <sub>
        sh-circuitで使用しているRP2040用のプログラム
    </sub>
</div>

<br/>

## Table of Contents
- [Requirements](#requirements)
- [How to Build](#how-to-build)
- [Features](#features)
- [Author](#author)
- [LICENSE](#license)

## Requirements
### packages
```
$ sudo apt install git cmake gcc-arm-none-eabi gcc g++ libnewlib-arm-none-eabi libstdc++-arm-none-eabi-newlib build-essential ninja-build
```

## How to Build
### Release
```
$ mkdir build
$ cd build
$ cmake -G Ninja ..
$ ninja
```

### Debug
```
$ mkdir build
$ cd build
$ cmake -G Ninja -DCMAKE_BUILD_TYPE=Debug ..
$ ninja
```

## Features
- RP2040

## Author
[LiuToki](https://github.com/LiuToki)

## License
[MIT](./LICENCE)