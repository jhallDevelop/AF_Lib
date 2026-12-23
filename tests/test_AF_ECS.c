#include "AF_TestFramework.h"
#include "AF_Tests.h"
#include "ECS/Entities/AF_ECS.h"
#include <string.h>

/* AF_ECS is large; keep fixtures static instead of on the stack. */
static AF_ECS s_ecs;
static AF_ECS s_sentinel;
static AF_ECS s_zero;

static void FillSentinel(void) {
    memset(&s_sentinel, 0xA5, sizeof(AF_ECS));
    memset(&s_ecs, 0xA5, sizeof(AF_ECS));
}

void Test_ECS_LoadBinary_NullArgs(void) {
    FillSentinel();
    AF_ECS_LoadECSFromBinary(NULL, &s_ecs);
    AF_TEST_ASSERT(memcmp(&s_ecs, &s_sentinel, sizeof(AF_ECS)) == 0,
                   "NULL file must not mutate _ecs");

    FILE* file = tmpfile();
    AF_TEST_ASSERT(file != NULL, "tmpfile should succeed");
    AF_ECS_LoadECSFromBinary(file, NULL);
    fclose(file);
}

void Test_ECS_LoadBinary_ShortRead(void) {
    FillSentinel();
    memset(&s_zero, 0, sizeof(AF_ECS));

    FILE* file = tmpfile();
    AF_TEST_ASSERT(file != NULL, "tmpfile should succeed");
    AF_TEST_ASSERT(fwrite(&s_zero, 1, sizeof(AF_ECS) - 1, file) == sizeof(AF_ECS) - 1,
                   "short fixture write");
    rewind(file);
    AF_ECS_LoadECSFromBinary(file, &s_ecs);
    fclose(file);
    AF_TEST_ASSERT(memcmp(&s_ecs, &s_sentinel, sizeof(AF_ECS)) == 0,
                   "short read must not mutate _ecs");
}

void Test_ECS_LoadBinary_ExactSize(void) {
    FillSentinel();
    memset(&s_zero, 0, sizeof(AF_ECS));

    FILE* file = tmpfile();
    AF_TEST_ASSERT(file != NULL, "tmpfile should succeed");
    AF_TEST_ASSERT(fwrite(&s_zero, 1, sizeof(AF_ECS), file) == sizeof(AF_ECS),
                   "exact-size fixture write");
    rewind(file);
    AF_ECS_LoadECSFromBinary(file, &s_ecs);
    fclose(file);
    AF_TEST_ASSERT(memcmp(&s_ecs, &s_zero, sizeof(AF_ECS)) == 0,
                   "exact-size read should load the struct");
}
