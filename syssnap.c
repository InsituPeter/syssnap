#include <windows.h>
#include <stdio.h>

static const char *arch_str(WORD arch) {
    switch (arch) {
        case PROCESSOR_ARCHITECTURE_AMD64: return "x64 (AMD64/Intel64)";
        case PROCESSOR_ARCHITECTURE_ARM:   return "ARM";
        case PROCESSOR_ARCHITECTURE_ARM64: return "ARM64";
        case PROCESSOR_ARCHITECTURE_IA64:  return "Intel Itanium (IA-64)";
        case PROCESSOR_ARCHITECTURE_INTEL: return "x86";
        default:                           return "Unknown";
    }
}

static void section(const char *title) {
    printf("\n  [ %s ]\n", title);
}

static void get_computer_name(void) {
    char name[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD sz = sizeof(name);
    if (GetComputerNameA(name, &sz))
        printf("  Computer Name  : %s\n", name);
}

static void get_os_info(void) {
    HKEY hk;
    char product[256] = "Windows";
    char version[64]  = "";
    char build[16]    = "?";
    DWORD sz;

    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
                      "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
                      0, KEY_READ, &hk) == ERROR_SUCCESS) {
        sz = sizeof(product); RegQueryValueExA(hk, "ProductName",        NULL, NULL, (LPBYTE)product, &sz);
        sz = sizeof(version); RegQueryValueExA(hk, "DisplayVersion",     NULL, NULL, (LPBYTE)version, &sz);
        sz = sizeof(build);   RegQueryValueExA(hk, "CurrentBuildNumber", NULL, NULL, (LPBYTE)build,   &sz);
        RegCloseKey(hk);
    }

    if (version[0])
        printf("  OS             : %s %s (Build %s)\n", product, version, build);
    else
        printf("  OS             : %s (Build %s)\n", product, build);
}

static void get_cpu_info(void) {
    SYSTEM_INFO si;
    GetNativeSystemInfo(&si);
    printf("  Architecture   : %s\n", arch_str(si.wProcessorArchitecture));
    printf("  Logical CPUs   : %u\n", (unsigned)si.dwNumberOfProcessors);
    printf("  Processor Level: %u\n", (unsigned)si.wProcessorLevel);
}

static void get_memory_info(void) {
    MEMORYSTATUSEX mem = { sizeof(mem) };
    if (!GlobalMemoryStatusEx(&mem)) return;
    printf("  Total RAM      : %llu MB\n", (unsigned long long)(mem.ullTotalPhys / (1024ULL * 1024)));
    printf("  Available RAM  : %llu MB\n", (unsigned long long)(mem.ullAvailPhys / (1024ULL * 1024)));
    printf("  Memory Load    : %lu%%\n",   mem.dwMemoryLoad);
}

static void get_disk_info(void) {
    DWORD drives = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        if (!(drives & (1u << i))) continue;
        char drv[] = { (char)('A' + i), ':', '\\', '\0' };
        ULARGE_INTEGER avail, total, free;
        if (GetDiskFreeSpaceExA(drv, &avail, &total, &free))
            printf("  %s  Total: %6llu GB   Free: %6llu GB\n", drv,
                   (unsigned long long)(total.QuadPart / (1024ULL * 1024 * 1024)),
                   (unsigned long long)(free.QuadPart  / (1024ULL * 1024 * 1024)));
        else
            printf("  %s  (no media or access denied)\n", drv);
    }
}

int main(void) {
    puts("========================================");
    puts("       S Y S S N A P   v1.0            ");
    puts("========================================");

    section("System");
    get_computer_name();
    get_os_info();

    section("CPU");
    get_cpu_info();

    section("Memory");
    get_memory_info();

    section("Disk");
    get_disk_info();

    puts("\n========================================");
    return 0;
}
