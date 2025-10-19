# Arch Linux shaderc link test

* Install toolchain if necessary:

`sudo pacman -Syu gcc gcc-libs cmake ninja`

* Install `shaderc` and other dependencies:

`sudo pacman -Syu shaderc spirv-tools glslang vulkan-headers`

* To build, execute the following commands in this folder:

`cmake -S . -B build`

`cmake --build build`

* It should fail at this step on Arch Linux.

* If built with the correct setup, test the program by executing the following command:

`build/arch-linux-shaderc-link-test`

* Should print `Successfully compiled!` `Exiting...` and exit with return code 0.
