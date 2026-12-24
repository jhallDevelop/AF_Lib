#include "AF_TestFramework.h"
#include "AF_Tests.h"
#include "AF_Lighting.h"
#include "ECS/Components/AF_CLight.h"
#include "ECS/Components/AF_Component.h"
#include "ECS/Entities/AF_ECS.h"
#include <string.h>

/* AF_ECS is large; keep the fixture static instead of on the stack. */
static AF_ECS s_ecs;

static void ResetEcs(uint32_t entityCount) {
    memset(&s_ecs, 0, sizeof(AF_ECS));
    s_ecs.entitiesCount = entityCount;
}

static void AddLight(uint32_t index, enum AF_Light_Type_e type) {
    s_ecs.entities[index].flags = AF_Component_SetEnabled(0, AF_TRUE);
    s_ecs.lights[index] = AF_CLight_ADD();
    s_ecs.lights[index].lightType = type;
}

void Test_Lighting_EntityZeroAmbientAndSpot(void) {
    ResetEcs(3);
    AddLight(0, AF_LIGHT_TYPE_AMBIENT);
    AddLight(1, AF_LIGHT_TYPE_SPOT);
    AddLight(2, AF_LIGHT_TYPE_POINT);

    AF_LightingData data = AF_LightingData_ZERO();
    AF_Lighting_UpdateLighting(&s_ecs, &data);

    AF_TEST_ASSERT(data.hasAmbientLight == AF_TRUE, "Ambient light at entity 0 must be found");
    AF_TEST_EQUAL_INT(data.ambientLightEntityIndex, 0);
    AF_TEST_ASSERT(data.hasSpotLight == AF_TRUE, "Spot light must be found");
    AF_TEST_EQUAL_INT(data.spotLightEntityIndex, 1);
    AF_TEST_EQUAL_INT(data.pointLightsFound, 1);
    AF_TEST_EQUAL_INT(data.pointLightIndexArray[0], 2);
}

void Test_Lighting_DuplicateAmbientAndSpotKeepFirst(void) {
    ResetEcs(5);
    AddLight(0, AF_LIGHT_TYPE_AMBIENT);
    AddLight(1, AF_LIGHT_TYPE_SPOT);
    AddLight(3, AF_LIGHT_TYPE_AMBIENT);
    AddLight(4, AF_LIGHT_TYPE_SPOT);

    AF_LightingData data = AF_LightingData_ZERO();
    AF_Lighting_UpdateLighting(&s_ecs, &data);

    AF_TEST_EQUAL_INT(data.ambientLightEntityIndex, 0);
    AF_TEST_EQUAL_INT(data.spotLightEntityIndex, 1);
}

void Test_Lighting_PointLightsCappedWhenMaxLightsExceedsArray(void) {
    ResetEcs(6);
    for (uint32_t i = 0; i < 6; i++) {
        AddLight(i, AF_LIGHT_TYPE_POINT);
    }

    AF_LightingData data = AF_LightingData_ZERO();
    data.maxLights = 10; /* user-editable in the editor; exceeds MAX_LIGHT_NUM */
    /* Stale entries must be cleared by the bounded clear loop. */
    for (uint16_t i = 0; i < MAX_LIGHT_NUM; i++) {
        data.pointLightIndexArray[i] = 99;
    }
    data.pointLightsFound = 99;

    AF_Lighting_UpdateLighting(&s_ecs, &data);

    AF_TEST_EQUAL_INT(data.pointLightsFound, MAX_LIGHT_NUM);
    for (uint16_t i = 0; i < MAX_LIGHT_NUM; i++) {
        AF_TEST_EQUAL_INT(data.pointLightIndexArray[i], i);
    }
}

void Test_Lighting_MaxLightsRespected(void) {
    ResetEcs(4);
    for (uint32_t i = 0; i < 4; i++) {
        AddLight(i, AF_LIGHT_TYPE_POINT);
    }

    AF_LightingData data = AF_LightingData_ZERO();
    data.maxLights = 2;
    AF_Lighting_UpdateLighting(&s_ecs, &data);

    AF_TEST_EQUAL_INT(data.pointLightsFound, 2);
    AF_TEST_EQUAL_INT(data.pointLightIndexArray[0], 0);
    AF_TEST_EQUAL_INT(data.pointLightIndexArray[1], 1);
    AF_TEST_EQUAL_INT(data.pointLightIndexArray[2], 0);
}

void Test_Lighting_DisabledLightsSkipped(void) {
    ResetEcs(3);
    AddLight(0, AF_LIGHT_TYPE_AMBIENT);
    AddLight(1, AF_LIGHT_TYPE_POINT);
    AddLight(2, AF_LIGHT_TYPE_POINT);
    /* Disable the ambient light component and the second point light's entity. */
    s_ecs.lights[0].enabled = AF_Component_SetEnabled(s_ecs.lights[0].enabled, AF_FALSE);
    s_ecs.entities[2].flags = AF_Component_SetEnabled(s_ecs.entities[2].flags, AF_FALSE);

    AF_LightingData data = AF_LightingData_ZERO();
    AF_Lighting_UpdateLighting(&s_ecs, &data);

    AF_TEST_ASSERT(data.hasAmbientLight == AF_FALSE, "Disabled ambient light must be skipped");
    AF_TEST_EQUAL_INT(data.pointLightsFound, 1);
    AF_TEST_EQUAL_INT(data.pointLightIndexArray[0], 1);
}
