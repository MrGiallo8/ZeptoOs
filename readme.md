# Zepto OS

An Hobby Operating System 32bit protected mode, programmed in C by @MrGiallo8

## Prerequisites

1. Qemu emulator

## Installation 

1. Go to [ZeptoOs site](https://zepto-os.vercel.app/)
2. Download `kernel.bin` & `fs.img`
3. Open your terminal/cmd in the directory where you downloaded the files
4. Run the following command: 
   ```qemu-system-i386 -kernel kernel.bin -vga std -drive file=fs.img,format=raw,if=ide -audiodev sdl,id=audio0 -machine pcspk-audiodev=audio0```
5. Enjoy!

## Contributing

Pull requests are welcome! (Even if this is a solo hobby project and nobody will probably care, contributions or bug reports are always appreciated).

## License

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)
This project is licensed under the GNU General Public License v3.0.
