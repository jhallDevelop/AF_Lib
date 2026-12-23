#include "AF_TestFramework.h"
#include "AF_Tests.h"
#include "AF_Script_Engine.h"
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define TEST_MKDIR(p) _mkdir(p)
#define TEST_RMDIR(p) _rmdir(p)
#else
#include <sys/stat.h>
#include <unistd.h>
#define TEST_MKDIR(p) mkdir((p), 0755)
#define TEST_RMDIR(p) rmdir(p)
#endif

void Test_Script_ResolvePath_NullOrEmpty(void) {
    char outPath[AF_MAX_PATH_CHAR_SIZE] = {0};
    af_bool_t res = AF_Script_ResolvePath("scripts/Missing", "Missing", "build/tests", "WEB", "", NULL, 0);
    AF_TEST_ASSERT(res == AF_FALSE, "AF_Script_ResolvePath should return AF_FALSE for NULL output");

    res = AF_Script_ResolvePath("", "", "build/tests/nonexistent_dir", "WEB", "", outPath, sizeof(outPath));
    AF_TEST_ASSERT(res == AF_FALSE, "AF_Script_ResolvePath should return AF_FALSE when no script path or name matches");
}

void Test_Script_ResolvePath_HostFallbackForWeb(void) {
    const char* hostPlatform = AF_Script_GetHostPlatformName();
    const char* ext = AF_Script_GetBinaryExtension();

    char dirBin[AF_MAX_PATH_CHAR_SIZE] = {0};
    char dirPlat[AF_MAX_PATH_CHAR_SIZE] = {0};
    char dirScripts[AF_MAX_PATH_CHAR_SIZE] = {0};
    char scriptFile[AF_MAX_PATH_CHAR_SIZE] = {0};

    const char* root = "build/tests/tmp_script_proj";
    TEST_MKDIR(root);
    snprintf(dirBin, sizeof(dirBin), "%s/bin", root);
    TEST_MKDIR(dirBin);
    snprintf(dirPlat, sizeof(dirPlat), "%s/%s", dirBin, hostPlatform);
    TEST_MKDIR(dirPlat);
    snprintf(dirScripts, sizeof(dirScripts), "%s/scripts", dirPlat);
    TEST_MKDIR(dirScripts);

    snprintf(scriptFile, sizeof(scriptFile), "%s/LoadSceneButton%s", dirScripts, ext);
    FILE* f = fopen(scriptFile, "wb");
    AF_TEST_ASSERT(f != NULL, "Should create temporary script binary fixture");
    if (f != NULL) {
        fwrite("test", 1, 4, f);
        fclose(f);
    }

    char outPath[AF_MAX_PATH_CHAR_SIZE] = {0};
    af_bool_t resolved = AF_Script_ResolvePath(
        "scripts/LoadSceneButton",
        "LoadSceneButton",
        root,
        "WEB",
        "",
        outPath,
        sizeof(outPath));

    AF_TEST_ASSERT(resolved == AF_TRUE, "AF_Script_ResolvePath should resolve host binary when target is WEB and extension is omitted");
    AF_TEST_ASSERT(strcmp(outPath, scriptFile) == 0, "Resolved path should match host bin/<hostPlatform>/scripts/<name><ext>");

    remove(scriptFile);
    TEST_RMDIR(dirScripts);
    TEST_RMDIR(dirPlat);
    TEST_RMDIR(dirBin);
    TEST_RMDIR(root);
}
