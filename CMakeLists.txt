cmake_minimum_required(VERSION 3.25)

project(arch-linux-shaderc-link-test)
add_executable(${PROJECT_NAME} ${PROJECT_NAME}.cpp)

# This one should work according to https://cmake.org/cmake/help/latest/module/FindVulkan.html#imported-targets
# "Vulkan::shaderc_combined"
# "Added in version 3.24."
# "Target encapsulating the shaderc_combined library usage requirements, available if this library is found in the SDK."
# find_package(Vulkan COMPONENTS shaderc_combined REQUIRED)
# target_link_libraries(${PROJECT_NAME} Vulkan::shaderc_combined)

# At least we get meaningful error messages. Let's add the dependencies even though we really don't need to:
# find_package(Vulkan COMPONENTS glslang SPIRV-Tools shaderc_combined REQUIRED)
# target_link_libraries(${PROJECT_NAME} Vulkan::glslang Vulkan::SPIRV-Tools Vulkan::shaderc_combined)

# All relevant targets linked and there are still some undefined references.
# SPIRV-Tools-opt doesn't exist in CMake's FindVulkan targets. So let's switch to official documentation:
# https://github.com/google/shaderc/blob/main/libshaderc/README.md#integrating-libshaderc
target_link_libraries(${PROJECT_NAME} shaderc_combined)

# Same dependency errors as the first case.
# According to the documentation we shouldn't need to link dependencies when using shaderc_combined:
# "The other is libshaderc_combined, which is a static library containing libshaderc and all of its dependencies."

# Let's use the default shaderc and link the dependencies in specified order:
# "If the external project does not use CMake and cannot use libshaderc_combined, the following libraries
#  or their platform-dependent counterparts should be linked in the order specified."
# target_link_libraries(${PROJECT_NAME} shaderc glslang shaderc_util SPIRV SPIRV-Tools-opt SPIRV-Tools)

# shaderc_util doesn't exist in shaderc package! Try again without it:
# target_link_libraries(${PROJECT_NAME} shaderc glslang SPIRV SPIRV-Tools-opt SPIRV-Tools)

# Fails without it. Maybe it's contained in shaderc_combined?
# target_link_libraries(${PROJECT_NAME} shaderc_combined glslang SPIRV SPIRV-Tools-opt SPIRV-Tools)

# Finally it works! But this shouldn't be the way to make it work according to the official documentation!
# We DO USE CMake and libshaderc_combined! There is something wrong here! Most above cases work on Ubuntu!

# This one works on Arch too! shaderc_combined should also be as simple as that!
# target_link_libraries(${PROJECT_NAME} shaderc_shared)
