#include "AF_Project.h"
#include "AF_File.h"
#include "AF_Log.h"
#include "AF_Lib_Define.h"

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#include <unistd.h>
#endif

/* Pure C11 project-directory helpers (no Renderer/Physics deps, headless-testable). */

static af_bool_t AF_ProjectFiles_NameIsValid(const char* _name) {
    size_t i;
    if (_name == NULL || _name[0] == '\0') return AF_FALSE;
    if (strcmp(_name, ".") == 0 || strcmp(_name, "..") == 0) return AF_FALSE;
    if (strstr(_name, "..") != NULL) return AF_FALSE;
    for (i = 0; _name[i] != '\0'; i++) {
        unsigned char c = (unsigned char)_name[i];
        if (c == '/' || c == '\\' || c == '"') return AF_FALSE;
        if (c < 0x20 || c == 0x7f) return AF_FALSE;
    }
    return AF_TRUE;
}

static af_bool_t AF_ProjectFiles_Validate(const char* _root, const char* _name) {
    size_t i;
    if (_root == NULL || _root[0] == '\0') return AF_FALSE;
    for (i = 0; _root[i] != '\0'; i++) {
        unsigned char c = (unsigned char)_root[i];
        if (c < 0x20 || c == 0x7f) return AF_FALSE;
    }
    if (!AF_ProjectFiles_NameIsValid(_name)) return AF_FALSE;
    if (strlen(_root) + strlen(_name) + 32 >= (size_t)AF_MAX_PATH_CHAR_SIZE) return AF_FALSE;
    return AF_TRUE;
}

/* Builds "<root>/<name>" into _out; caller must have validated lengths. */
static af_bool_t AF_ProjectFiles_BuildPath(char* _out, uint32_t _outSize, const char* _root, const char* _name) {
    int n = snprintf(_out, _outSize, "%s/%s", _root, _name);
    if (n < 0 || (uint32_t)n >= _outSize) return AF_FALSE;
    AF_File_NormalisePath(_out);
    return AF_TRUE;
}

af_bool_t AF_Project_CreateFromTemplate(const char* _root, const char* _name) {
    char rootBuf[AF_MAX_PATH_CHAR_SIZE];
    char dirPath[AF_MAX_PATH_CHAR_SIZE];
    char jsonPath[AF_MAX_PATH_CHAR_SIZE];
    FILE* f;
    int n;

    if (AF_ProjectFiles_Validate(_root, _name) != AF_TRUE) {
        AF_Log_Error("AF_Project_CreateFromTemplate: invalid root or name\n");
        return AF_FALSE;
    }
    n = snprintf(rootBuf, sizeof(rootBuf), "%s", _root);
    if (n < 0 || (uint32_t)n >= sizeof(rootBuf)) return AF_FALSE;
    AF_File_NormalisePath(rootBuf);

    if (!AF_ProjectFiles_BuildPath(dirPath, sizeof(dirPath), rootBuf, _name)) return AF_FALSE;
    if (AF_File_Exists(dirPath) == AF_TRUE) {
        AF_Log_Error("AF_Project_CreateFromTemplate: already exists: %s\n", dirPath);
        return AF_FALSE;
    }
    if (AF_File_Exists(rootBuf) != AF_TRUE) {
        if (AF_File_MakeDirectory(rootBuf) != AF_TRUE) return AF_FALSE;
    }
    if (AF_File_MakeDirectory(dirPath) != AF_TRUE) return AF_FALSE;

    n = snprintf(jsonPath, sizeof(jsonPath), "%s/appData.json", dirPath);
    if (n < 0 || (uint32_t)n >= (int)sizeof(jsonPath)) return AF_FALSE;
    AF_File_NormalisePath(jsonPath);

    f = AF_File_Open(jsonPath, "w");
    if (f == NULL) return AF_FALSE;
    if (fprintf(f, "{\"name\": \"%s\"}\n", _name) < 0) {
        (void)AF_File_Close(f);
        return AF_FALSE;
    }
    if (AF_File_Close(f) != AF_TRUE) return AF_FALSE;
    return AF_TRUE;
}

af_bool_t AF_Project_Rename(const char* _root, const char* _oldName, const char* _newName) {
    char rootBuf[AF_MAX_PATH_CHAR_SIZE];
    char srcPath[AF_MAX_PATH_CHAR_SIZE];
    char dstPath[AF_MAX_PATH_CHAR_SIZE];
    int n;

    if (AF_ProjectFiles_Validate(_root, _oldName) != AF_TRUE) return AF_FALSE;
    if (AF_ProjectFiles_Validate(_root, _newName) != AF_TRUE) return AF_FALSE;
    n = snprintf(rootBuf, sizeof(rootBuf), "%s", _root);
    if (n < 0 || (uint32_t)n >= sizeof(rootBuf)) return AF_FALSE;
    AF_File_NormalisePath(rootBuf);
    if (!AF_ProjectFiles_BuildPath(srcPath, sizeof(srcPath), rootBuf, _oldName)) return AF_FALSE;
    if (!AF_ProjectFiles_BuildPath(dstPath, sizeof(dstPath), rootBuf, _newName)) return AF_FALSE;
    if (AF_File_Exists(srcPath) != AF_TRUE) return AF_FALSE;
    if (AF_File_Exists(dstPath) == AF_TRUE) return AF_FALSE;
    if (rename(srcPath, dstPath) != 0) {
        AF_Log_Error("AF_Project_Rename: rename failed: %s -> %s\n", srcPath, dstPath);
        return AF_FALSE;
    }
    return AF_TRUE;
}

/* Recursive delete without shelling out. Path is a validated root/<name> target. */
static af_bool_t AF_ProjectFiles_DeleteRecursive(const char* _path) {
    struct stat st;
    if (_path == NULL || stat(_path, &st) != 0) return AF_FALSE;
#ifdef _WIN32
    if ((st.st_mode & S_IFDIR) == 0) {
        return (remove(_path) == 0) ? AF_TRUE : AF_FALSE;
    } else {
        char pattern[AF_MAX_PATH_CHAR_SIZE];
        WIN32_FIND_DATAA findData;
        HANDLE hFind;
        int n = snprintf(pattern, sizeof(pattern), "%s\\*", _path);
        if (n < 0 || (uint32_t)n >= sizeof(pattern)) return AF_FALSE;
        hFind = FindFirstFileA(pattern, &findData);
        if (hFind != INVALID_HANDLE_VALUE) {
            af_bool_t ok = AF_TRUE;
            do {
                char child[AF_MAX_PATH_CHAR_SIZE];
                int cn;
                if (strcmp(findData.cFileName, ".") == 0 || strcmp(findData.cFileName, "..") == 0) continue;
                cn = snprintf(child, sizeof(child), "%s\\%s", _path, findData.cFileName);
                if (cn < 0 || (uint32_t)cn >= sizeof(child)) { ok = AF_FALSE; break; }
                AF_File_NormalisePath(child);
                if (AF_ProjectFiles_DeleteRecursive(child) != AF_TRUE) ok = AF_FALSE;
            } while (FindNextFileA(hFind, &findData) != 0);
            FindClose(hFind);
            if (ok != AF_TRUE) return AF_FALSE;
        }
        return (RemoveDirectoryA(_path) != 0) ? AF_TRUE : AF_FALSE;
    }
#else
    if ((st.st_mode & S_IFDIR) == 0) {
        return (remove(_path) == 0) ? AF_TRUE : AF_FALSE;
    } else {
        DIR* dir = opendir(_path);
        af_bool_t ok = AF_TRUE;
        if (dir == NULL) return AF_FALSE;
        for (;;) {
            struct dirent* dp = readdir(dir);
            char child[AF_MAX_PATH_CHAR_SIZE];
            int cn;
            if (dp == NULL) break;
            if (strcmp(dp->d_name, ".") == 0 || strcmp(dp->d_name, "..") == 0) continue;
            cn = snprintf(child, sizeof(child), "%s/%s", _path, dp->d_name);
            if (cn < 0 || (uint32_t)cn >= sizeof(child)) { ok = AF_FALSE; break; }
            AF_File_NormalisePath(child);
            if (AF_ProjectFiles_DeleteRecursive(child) != AF_TRUE) ok = AF_FALSE;
        }
        closedir(dir);
        if (ok != AF_TRUE) return AF_FALSE;
        return (rmdir(_path) == 0) ? AF_TRUE : AF_FALSE;
    }
#endif
}

af_bool_t AF_Project_Delete(const char* _root, const char* _name) {
    char rootBuf[AF_MAX_PATH_CHAR_SIZE];
    char targetPath[AF_MAX_PATH_CHAR_SIZE];
    int n;

    if (AF_ProjectFiles_Validate(_root, _name) != AF_TRUE) return AF_FALSE;
    n = snprintf(rootBuf, sizeof(rootBuf), "%s", _root);
    if (n < 0 || (uint32_t)n >= sizeof(rootBuf)) return AF_FALSE;
    AF_File_NormalisePath(rootBuf);
    if (!AF_ProjectFiles_BuildPath(targetPath, sizeof(targetPath), rootBuf, _name)) return AF_FALSE;
    if (AF_File_Exists(targetPath) != AF_TRUE) return AF_FALSE;
    if (AF_ProjectFiles_DeleteRecursive(targetPath) != AF_TRUE) {
        AF_Log_Error("AF_Project_Delete: failed to delete: %s\n", targetPath);
        return AF_FALSE;
    }
    return AF_TRUE;
}
