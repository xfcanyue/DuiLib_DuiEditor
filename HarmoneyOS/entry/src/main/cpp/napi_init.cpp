#include <napi/native_api.h>
#include <SDL3/SDL.h>

static napi_value InitSDLVideo(napi_env env, napi_callback_info info) {
    bool ok = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);
    napi_value result;
    napi_get_boolean(env, ok, &result);
    return result;
}

EXTERN_C_START
static napi_value Init(napi_env env, napi_value exports) {
    napi_property_descriptor desc[] = {
        { "initSDLVideo", nullptr, InitSDLVideo, nullptr, nullptr, nullptr, napi_default, nullptr }
    };
    napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc);
    return exports;
}
EXTERN_C_END

static napi_module demoModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = Init,
    .nm_modname = "earlysdl",
    .nm_priv = nullptr,
    .reserved = { 0 },
};

extern "C" __attribute__((constructor)) void RegisterEarlySDL(void) {
    napi_module_register(&demoModule);
}