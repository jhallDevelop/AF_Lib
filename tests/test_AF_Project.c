#include "AF_TestFramework.h"
#include "AF_Tests.h"
#include "AF_Project.h"
#include "AF_File.h"

#include <stdio.h>

#define TEST_ROOT "af_project_test_root"

static void CleanupRoot(void) {
    (void)AF_Project_Delete(TEST_ROOT, "AlphaProj");
    (void)AF_Project_Delete(TEST_ROOT, "BetaProj");
    (void)remove(TEST_ROOT);
}

void Test_Project_CreateRenameDelete_RoundTrip(void) {
    af_bool_t created, jsonExists, renamed, oldGone, newExists, deleted, goneAfterDelete;

    CleanupRoot();

    created = AF_Project_CreateFromTemplate(TEST_ROOT, "AlphaProj");
    jsonExists = AF_File_Exists(TEST_ROOT "/AlphaProj/appData.json");
    renamed = AF_Project_Rename(TEST_ROOT, "AlphaProj", "BetaProj");
    oldGone = (AF_File_Exists(TEST_ROOT "/AlphaProj") == AF_FALSE) ? AF_TRUE : AF_FALSE;
    newExists = AF_File_Exists(TEST_ROOT "/BetaProj/appData.json");
    deleted = AF_Project_Delete(TEST_ROOT, "BetaProj");
    goneAfterDelete = (AF_File_Exists(TEST_ROOT "/BetaProj") == AF_FALSE) ? AF_TRUE : AF_FALSE;

    CleanupRoot();

    AF_TEST_ASSERT(created == AF_TRUE, "CreateFromTemplate should succeed");
    AF_TEST_ASSERT(jsonExists == AF_TRUE, "appData.json should exist after create");
    AF_TEST_ASSERT(renamed == AF_TRUE, "Rename should succeed");
    AF_TEST_ASSERT(oldGone == AF_TRUE, "old project dir should be gone after rename");
    AF_TEST_ASSERT(newExists == AF_TRUE, "renamed project appData.json should exist");
    AF_TEST_ASSERT(deleted == AF_TRUE, "Delete should succeed");
    AF_TEST_ASSERT(goneAfterDelete == AF_TRUE, "project dir should be gone after delete");
    AF_TEST_ASSERT(AF_File_Exists(TEST_ROOT) == AF_FALSE, "test root should be cleaned up");
}

void Test_Project_InvalidNames_Rejected(void) {
    af_bool_t evilCreate, dotdotRename, dotdotDelete, nullRoot, nullName, emptyName, emptyRoot, rootCreated;

    CleanupRoot();

    evilCreate = AF_Project_CreateFromTemplate(TEST_ROOT, "../evil");
    dotdotRename = AF_Project_Rename(TEST_ROOT, "AlphaProj", "..");
    dotdotDelete = AF_Project_Delete(TEST_ROOT, "..");
    nullRoot = AF_Project_CreateFromTemplate(NULL, "AlphaProj");
    nullName = AF_Project_CreateFromTemplate(TEST_ROOT, NULL);
    emptyName = AF_Project_CreateFromTemplate(TEST_ROOT, "");
    emptyRoot = AF_Project_CreateFromTemplate("", "AlphaProj");
    rootCreated = AF_File_Exists(TEST_ROOT);

    CleanupRoot();

    AF_TEST_ASSERT(evilCreate == AF_FALSE, "Create with ../evil name should fail");
    AF_TEST_ASSERT(dotdotRename == AF_FALSE, "Rename to .. should fail");
    AF_TEST_ASSERT(dotdotDelete == AF_FALSE, "Delete .. should fail");
    AF_TEST_ASSERT(nullRoot == AF_FALSE, "Create with NULL root should fail");
    AF_TEST_ASSERT(nullName == AF_FALSE, "Create with NULL name should fail");
    AF_TEST_ASSERT(emptyName == AF_FALSE, "Create with empty name should fail");
    AF_TEST_ASSERT(emptyRoot == AF_FALSE, "Create with empty root should fail");
    AF_TEST_ASSERT(rootCreated == AF_FALSE, "invalid calls should not create the test root");
}
