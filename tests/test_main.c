#include "AF_TestFramework.h"
#include "AF_Tests.h"

int g_af_tests_passed = 0;
int g_af_tests_failed = 0;

int main(void) {
    AF_RUN_TEST(Test_AddShader_Null);
    AF_RUN_TEST(Test_AddShader_One);
    AF_RUN_TEST(Test_AddMesh_ReturnsRightSlot);
    AF_RUN_TEST(Test_AddTexture_AddThenGet);
    AF_RUN_TEST(Test_GetTexture_NotFound);
    AF_RUN_TEST(Test_AddFont_Duplicates);
    AF_RUN_TEST(Test_Boundaries);
    AF_RUN_TEST(Test_Input_ZeroInit);
    AF_RUN_TEST(Test_MeshLoad_HeaderAvailable);
    AF_RUN_TEST(Test_Script_ResolvePath_NullOrEmpty);
    AF_RUN_TEST(Test_Script_ResolvePath_HostFallbackForWeb);
    AF_RUN_TEST(Test_File_OpenMissing_ReadMode_ReturnsNull);
    AF_RUN_TEST(Test_File_OpenMissing_WriteMode_CreatesFile);
    AF_RUN_TEST(Test_Project_CreateRenameDelete_RoundTrip);
    AF_RUN_TEST(Test_Project_InvalidNames_Rejected);
    AF_RUN_TEST(Test_ECS_LoadBinary_NullArgs);
    AF_RUN_TEST(Test_ECS_LoadBinary_ShortRead);
    AF_RUN_TEST(Test_ECS_LoadBinary_ExactSize);
    AF_RUN_TEST(Test_Lighting_EntityZeroAmbientAndSpot);
    AF_RUN_TEST(Test_Lighting_DuplicateAmbientAndSpotKeepFirst);
    AF_RUN_TEST(Test_Lighting_PointLightsCappedWhenMaxLightsExceedsArray);
    AF_RUN_TEST(Test_Lighting_MaxLightsRespected);
    AF_RUN_TEST(Test_Lighting_DisabledLightsSkipped);

    AF_PRINT_SUMMARY();
    return g_af_tests_failed ? 1 : 0;
}
