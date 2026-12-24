#ifndef AF_TESTS_H
#define AF_TESTS_H

#ifdef __cplusplus
extern "C" {
#endif

void Test_AddShader_Null(void);
void Test_AddShader_One(void);
void Test_AddMesh_ReturnsRightSlot(void);
void Test_AddTexture_AddThenGet(void);
void Test_GetTexture_NotFound(void);
void Test_AddFont_Duplicates(void);
void Test_Boundaries(void);
void Test_Input_ZeroInit(void);
void Test_MeshLoad_HeaderAvailable(void);
void Test_Script_ResolvePath_NullOrEmpty(void);
void Test_Script_ResolvePath_HostFallbackForWeb(void);
void Test_File_OpenMissing_ReadMode_ReturnsNull(void);
void Test_File_OpenMissing_WriteMode_CreatesFile(void);
void Test_Project_CreateRenameDelete_RoundTrip(void);
void Test_Project_InvalidNames_Rejected(void);
void Test_ECS_LoadBinary_NullArgs(void);
void Test_ECS_LoadBinary_ShortRead(void);
void Test_ECS_LoadBinary_ExactSize(void);
void Test_Lighting_EntityZeroAmbientAndSpot(void);
void Test_Lighting_DuplicateAmbientAndSpotKeepFirst(void);
void Test_Lighting_PointLightsCappedWhenMaxLightsExceedsArray(void);
void Test_Lighting_MaxLightsRespected(void);
void Test_Lighting_DisabledLightsSkipped(void);

#ifdef __cplusplus
}
#endif

#endif // AF_TESTS_H
