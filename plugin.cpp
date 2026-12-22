#include <obs-module.h>

#include "patterns-source.hpp"
#include "slider-reset.hpp"

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("Patterns+", "en-US")

bool obs_module_load(void)
{
    blog(LOG_INFO, "[Patterns+] Loaded");

    patterns_source_register();
    slider_reset_init();
    return true;
}

void obs_module_unload(void)
{
    blog(LOG_INFO, "[Patterns+] Unloaded");
}
