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

#ifdef __cplusplus
}
#endif

#endif // AF_TESTS_H
