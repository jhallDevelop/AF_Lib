#include "AF_TestFramework.h"
#include "AF_Tests.h"
#include "AF_File.h"

#include <stdio.h>

void Test_File_OpenMissing_ReadMode_ReturnsNull(void) {
    FILE* f = AF_File_Open("af_test_file_missing_xyz.txt", "rb");
    AF_TEST_ASSERT(f == NULL, "read mode on missing file should return NULL");
    if (f != NULL) {
        AF_File_Close(f);
    }
}

void Test_File_OpenMissing_WriteMode_CreatesFile(void) {
    const char* tmpPath = "af_test_file_tmp_xyz.txt";
    (void)remove(tmpPath);

    FILE* f = AF_File_Open(tmpPath, "w");
    af_bool_t writeOk = AF_FALSE;
    if (f != NULL) {
        writeOk = (fputc('x', f) != EOF) ? AF_TRUE : AF_FALSE;
        (void)AF_File_Close(f);
    }

    FILE* readBack = AF_File_Open(tmpPath, "rb");
    af_bool_t readOk = AF_FALSE;
    if (readBack != NULL) {
        readOk = (fgetc(readBack) == 'x') ? AF_TRUE : AF_FALSE;
        (void)AF_File_Close(readBack);
    }

    (void)remove(tmpPath);

    AF_TEST_ASSERT(f != NULL, "write mode on missing file should create it");
    AF_TEST_ASSERT(writeOk == AF_TRUE, "writing a byte should succeed");
    AF_TEST_ASSERT(readBack != NULL, "read mode should succeed after write-create");
    AF_TEST_ASSERT(readOk == AF_TRUE, "byte written should be readable back");
}
