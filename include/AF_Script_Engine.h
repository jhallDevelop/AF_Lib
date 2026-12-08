/*
===============================================================================
AF_SCRIPT_ENGINE_H

Definitions for helper functions to load and use scripts 
===============================================================================
*/
#ifndef AF_SCRIPT_ENGINE_H
#define AF_SCRIPT_ENGINE_H
#include "AF_File.h"
#include "AF_Log.h"
#include "AF_AppData.h"
#ifdef _WIN32

#else
#include <dlfcn.h>
#endif
#include "ECS/Components/AF_Component.h"
#include "AF_Pre_Processor.h"

#define MAX_FUNCTION_NAME 1024

// Windows
#define AF_SCRIPT_WIN64_EXT ".dll"
#define AF_SCRIPT_WIN64_FOLDER "WIN64"

// OSX
#define AF_SCRIPT_OSX_EXT ".dylib"
#define AF_SCRIPT_OSX_FOLDER "OSX"

// Linux/Web
#define AF_SCRIPT_WEB_EXT ".so"
#define AF_SCRIPT_WEB_FOLDER "WEB"


#ifdef __cplusplus
extern "C" {    
#endif



void* AF_Script_Load(const char* _filePath, const char* _platformName);
uint32_t AF_Script_Bind_Functions(AF_CScript* _script, void* _scriptSharedObjPtr);
void AF_Script_Load_And_Bind_Functions(AF_AppData* _appData);
void AF_Script_UnLoad(void* _scriptSharedObjPtr);
void AF_Script_UnloadScripts(AF_ECS* _ecs);
ScriptFuncPtr AF_GetScriptFuncPtr(void* _sharedObjectPtr, const char* _funcName);
void AF_Script_Call_Start(AF_AppData* _appData);
void AF_Script_Call_Update(AF_AppData* _appData);
void AF_Script_Call_LateUpdate(AF_AppData* _appData);
void AF_Script_Call_Destroy(AF_AppData* _appData);
void AF_Script_SerialiseEditorVars(const char* _scriptPath, AF_CScript* _scriptComponent);
void AF_Script_ApplyEditorVars(AF_CScript* _script);
AF_EDITOR_VAR_TYPE_e AF_Script_MapStringToEditorVarType(const char* _typeString);
const char* AF_Script_GetBinaryExtension(void);
const char* AF_Script_GetHostPlatformName(void);
af_bool_t AF_Script_ResolvePath(const char* _scriptFullPath, const char* _scriptName, const char* _projectRoot, const char* _targetPlatform, const char* _exeDir, char* _outPath, uint32_t _outPathSize);



#ifdef __cplusplus
}
#endif

#endif
