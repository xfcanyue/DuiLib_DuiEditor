#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "App.h"

using namespace DuiLib;

static void ListDirRecursive(const char* path, int depth = 0) {
    DIR* dir = opendir(path);
    if (!dir) {
        DUITRACE("opendir FAILED: %s (errno=%d)", path, errno);
        return;
    }
    struct dirent* ent;
    while ((ent = readdir(dir)) != nullptr) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0) continue;

        char fullPath[1024];
        snprintf(fullPath, sizeof(fullPath), "%s/%s", path, ent->d_name);

        struct stat st;
        if (stat(fullPath, &st) != 0) {
           DUITRACE("stat FAILED: %s", fullPath);
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            DUITRACE("DIR : %s", fullPath);
            ListDirRecursive(fullPath, depth + 1);
        } else if (S_ISREG(st.st_mode)) {
            DUITRACE("FILE: %s (%ld bytes)", fullPath, (long)st.st_size);
        }
    }
    closedir(dir);
}

int main(int argc, char* argv[]) 
{
    DUITRACE("main entered");

    const char* filesDir = "/data/storage/el2/base/haps/entry/files";
    char skinPath[512];
    snprintf(skinPath, sizeof(skinPath), "%s/skin", filesDir);

    uiApp.SetAppName(_T("Test"));
    uiApp.SetResType_File(_T("skin"));
    CPaintManagerUI::SetResourcePath(skinPath);
    CPaintManagerUI::SetRenderEngineType(DuiLib_Render_Sdl);

    DUITRACE("ResourcePath = %s", CPaintManagerUI::GetResourcePath().toString());
    ListDirRecursive(filesDir);

    if (!uiApp.InitInstance(argc, argv)) {
        DUITRACE("InitInstance FAILED");
        while (true) { SDL_Delay(1000); }
    }
    DUITRACE("InitInstance OK");

    uiApp.Run();
    DUITRACE("Run() returned");
    uiApp.ExitInstance();
    return 0;
}