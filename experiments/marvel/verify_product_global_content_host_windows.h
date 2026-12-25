#ifndef HOST_TEST_ONLY_WINDOWS_DECLARATIONS
#define HOST_TEST_ONLY_WINDOWS_DECLARATIONS
/* Compile-only declarations for unreached native directory/slot helpers.
 * Linked with --gc-sections; no host Windows service is implemented. */
typedef void* HANDLE; typedef unsigned long DWORD;
typedef struct { DWORD dwFileAttributes; char cFileName[260]; } WIN32_FIND_DATAA;
#define ERROR_FILE_NOT_FOUND 2ul
#define ERROR_NO_MORE_FILES 18ul
#define FILE_ATTRIBUTE_DIRECTORY 16ul
#define INVALID_HANDLE_VALUE ((HANDLE)(long)-1)
extern HANDLE FindFirstFileA(const char*,WIN32_FIND_DATAA*);
extern int FindNextFileA(HANDLE,WIN32_FIND_DATAA*),FindClose(HANDLE);
extern DWORD GetLastError(void);
#endif
