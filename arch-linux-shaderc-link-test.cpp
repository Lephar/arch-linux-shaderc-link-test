#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <shaderc/shaderc.h>

int main() {
    shaderc_compiler_t compiler = shaderc_compiler_initialize();
    shaderc_compile_options_t options = shaderc_compile_options_initialize();

    shaderc_compile_options_set_source_language(options, shaderc_source_language_glsl);
    shaderc_compile_options_set_target_spirv(options, shaderc_spirv_version_1_6);
    shaderc_compile_options_set_target_env(options, shaderc_target_env_vulkan, shaderc_env_version_vulkan_1_4);

    const char *code = "#version 460 core\nvoid main(){}\n";
    size_t size = strlen(code);

    shaderc_compilation_result_t result = shaderc_compile_into_spv(compiler, code, size, shaderc_compute_shader, "shader", "main", options);
    shaderc_compilation_status status = shaderc_result_get_compilation_status(result);

    if(status != shaderc_compilation_status_success) {
        printf("%s", shaderc_result_get_error_message(result));

        shaderc_result_release(result);
        shaderc_compile_options_release(options);
        shaderc_compiler_release(compiler);

        return EXIT_FAILURE;
    }

    printf("Successfully compiled!\n");

    // TODO: Use the values in a meaningful way
    code = shaderc_result_get_bytes(result);
    size = shaderc_result_get_length(result);

    printf("Exiting...\n");

    shaderc_result_release(result);
    shaderc_compile_options_release(options);
    shaderc_compiler_release(compiler);

    return EXIT_SUCCESS;
}
