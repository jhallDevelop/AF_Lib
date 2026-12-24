/*
===============================================================================
AF_Lighting Implementation

Lighting system for managing and updating light data
Handles ambient, point, and spot lights

Headless: only the pure ECS scan lives here. The OpenGL uniform upload
(AF_Lighting_RenderForwardPointLights) is a platform implementation in
src/OpenGL/AF_OpenGL_Lighting.c.
===============================================================================
*/
#include "AF_Lib_Define.h"
#include "AF_Lighting.h"
#include "AF_Log.h"
#include "ECS/Components/AF_CLight.h"
#include "ECS/Entities/AF_ECS.h"

// =================================================================================================
// AF_Lighting_UpdateLighting
// Update lighting data by searching and storing the indices of active lights
// Used in later render passes
// =================================================================================================
void AF_Lighting_UpdateLighting(AF_ECS *_ecs, AF_LightingData *_lightingData){
	// Clear the lighting data so we can re-count fresh
	_lightingData->hasAmbientLight = AF_FALSE;
	_lightingData->hasSpotLight = AF_FALSE;
	_lightingData->ambientLightEntityIndex = 0;
	_lightingData->spotLightEntityIndex = 0;
	// pointLightIndexArray is fixed-size; never iterate it by maxLights,
	// which is user-editable and may exceed MAX_LIGHT_NUM.
	for(uint16_t x = 0; x < MAX_LIGHT_NUM; x++){
		_lightingData->pointLightIndexArray[x] = 0;
	}
	_lightingData->pointLightsFound = 0;

	// Effective point-light cap: maxLights, clamped to the array size.
	uint16_t maxPointLights = (_lightingData->maxLights < MAX_LIGHT_NUM)
		? (uint16_t)_lightingData->maxLights : (uint16_t)MAX_LIGHT_NUM;

	// Search all lights in the entities and store point lights, ambient, and spot light
	af_bool_t ambientLightFound = AF_FALSE;
	af_bool_t spotLightfound = AF_FALSE;
	af_bool_t allPointLightsFound = AF_FALSE;

	for(uint32_t i = 0; i < _ecs->entitiesCount; i++){
		// Early exit if we have found all available lights
		if(ambientLightFound == AF_TRUE && spotLightfound == AF_TRUE && allPointLightsFound == AF_TRUE){
			break;
		}

		AF_Entity* entity = &_ecs->entities[i];
		if(!AF_Component_GetEnabled(entity->flags)){
			continue;
		}

		AF_CLight* light = &_ecs->lights[i];
		if(!AF_Component_GetHasEnabled(light->enabled)){
			continue;
		}

		// Handle different light types
		if(light->lightType == AF_LIGHT_TYPE_AMBIENT){
			// Use the found flag, not the index: entity 0 is a valid light.
			if(ambientLightFound == AF_TRUE){
				AF_Log_Warning("AF_Lighting_UpdateLighting: Ambient Light already set (entityIndex %i). Can't set ambient light (entityIndex: %i). You are only allowed 1. Disable the others\n", _lightingData->ambientLightEntityIndex, i);
				continue;
			}
			_lightingData->ambientLightEntityIndex = (uint16_t)i;
			_lightingData->hasAmbientLight = AF_TRUE;
			ambientLightFound = AF_TRUE;
		}
		else if(light->lightType == AF_LIGHT_TYPE_POINT){
			if(_lightingData->pointLightsFound >= maxPointLights){
				AF_Log_Warning("AF_Lighting_UpdateLighting: Point Lights already maxed out (entityIndex %i, %i, %i, %i). Can't set point light (entityIndex: %i). You are only allowed %i. Disable the others\n",
					_lightingData->pointLightIndexArray[0],
					_lightingData->pointLightIndexArray[1],
					_lightingData->pointLightIndexArray[2],
					_lightingData->pointLightIndexArray[3], i, maxPointLights);
				allPointLightsFound = AF_TRUE;
				continue;
			}
			_lightingData->pointLightIndexArray[_lightingData->pointLightsFound] = (uint16_t)i;
			_lightingData->pointLightsFound++;
		}
		else if (light->lightType == AF_LIGHT_TYPE_SPOT){
			if(spotLightfound == AF_TRUE){
				AF_Log_Warning("AF_Lighting_UpdateLighting: Spot Light already set (entityIndex %i). Can't set spot light (entityIndex: %i). You are only allowed 1. Disable the others\n", _lightingData->spotLightEntityIndex, i);
				continue;
			}
			_lightingData->spotLightEntityIndex = (uint16_t)i;
			_lightingData->hasSpotLight = AF_TRUE;
			spotLightfound = AF_TRUE;
		}
	}
}
