#include <psp2/kernel/clib.h>
#include <psp2/kernel/modulemgr.h>
#include <taihen.h>


static tai_hook_ref_t checktimeRef;
static SceUID hook;


static int checktimePatched(void) {
    return 0;
}

void _start() __attribute__ ((weak, alias("module_start")));
int module_start(SceSize args, void *argp) {

    tai_module_info_t info;
    info.size = sizeof(info);

    if (taiGetModuleInfo(TAI_MAIN_MODULE, &info) >= 0) {
        hook = taiHookFunctionOffset(&checktimeRef, info.modid, 0, 0x48, 1, checktimePatched);
    }

    return SCE_KERNEL_START_SUCCESS;
}

int module_stop(SceSize args, void *argp) {
    if (hook >= 0)
        taiHookRelease(hook, checktimeRef);

    return SCE_KERNEL_STOP_SUCCESS;
}
