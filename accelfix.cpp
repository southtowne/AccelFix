#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsvc.h>
#include <conio.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <string>
#include <vector>
#include <algorithm>

#pragma comment(lib, "advapi32.lib")


struct Site {
    const char* name;
    uint32_t rva;
    std::vector<uint8_t> orig;
    std::vector<uint8_t> patched;
    std::vector<Site> extra;
};

struct WmInfo {
    uint32_t siteRva;
    std::vector<uint8_t> origSite;
    std::vector<uint8_t> sitePatch;
    uint32_t resumeRva;
    uint32_t caveRva;
    const char* payloadTemplate;
};

struct Variant {
    const char* build;
    const char* name;
    const char* fileVersionTag;
    std::vector<Site> sites;
    WmInfo wm;
};

static std::vector<uint8_t> H(const char* hex) {
    std::vector<uint8_t> out;
    while (*hex) {
        while (*hex == ' ') ++hex;
        if (!*hex) break;
        auto hv = [](char c) -> int {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            return -1;
        };
        int hi = hv(hex[0]);
        int lo = (hex[1] ? hv(hex[1]) : -1);
        if (hi < 0 || lo < 0) break;
        out.push_back(static_cast<uint8_t>((hi << 4) | lo));
        hex += 2;
    }
    return out;
}

static Site S(const char* name, uint32_t rva, const char* orig, const char* patched) {
    Site s;
    s.name = name;
    s.rva = rva;
    s.orig = H(orig);
    s.patched = H(patched);
    return s;
}

static Site WithExtra(Site s, const Site& extra) {
    s.extra.push_back(extra);
    return s;
}

static WmInfo W(uint32_t site, const char* origSite, const char* sitePatch,
                uint32_t resume, uint32_t cave, const char* tmpl) {
    WmInfo w;
    w.siteRva = site;
    w.origSite = H(origSite);
    w.sitePatch = H(sitePatch);
    w.resumeRva = resume;
    w.caveRva = cave;
    w.payloadTemplate = tmpl;
    return w;
}

static std::vector<Variant> MakeVariants() {
    std::vector<Variant> v;
    {
        Variant d;
        d.build = "22621"; d.name = "Windows 11 22H2"; d.fileVersionTag = "22621.457";
        d.sites = {
            S("GetMouseCoord_Gate1", 0xF7680, "74 1E", "73 1E"),
            S("GetMouseCoord_Gate2", 0xF7646, "75 16", "90 90"),
            S("ApplyAccelerationToDelta", 0xF7667, "EB 1F", "EB 37"),
            WithExtra(S("ForceSensitivity1to1", 0x23BA54, "0F 84 BA 01 00 00", "0F 83 BA 01 00 00"),
                      S("GetNormalizedMouseSensitivityFactor", 0xF71A2, "48 89 5C 24 08 48", "B8 00 01 00 00 C3")),
        };
        d.wm = W(0x23824F, "E8 90 22 01 00", "E9 C1 0D 0D 00", 0x238254, 0x309015,
                 "C7 43 0C <DX> C7 43 10 <DY> E8 BC 14 F4 FF E9 27 F2 F2 FF");
        v.push_back(d);
    }
    {
        Variant d;
        d.build = "22631"; d.name = "Windows 11 23H2"; d.fileVersionTag = "22631.5624";
        d.sites = {
            S("GetMouseCoord_Gate1", 0xE683A, "74 1E", "73 1E"),
            S("GetMouseCoord_Gate2", 0xE6800, "75 16", "90 90"),
            S("ApplyAccelerationToDelta", 0xE6821, "EB 1F", "EB 37"),
            WithExtra(S("ForceSensitivity1to1", 0x1FE264, "0F 84 BA 01 00 00", "0F 83 BA 01 00 00"),
                      S("GetNormalizedMouseSensitivityFactor", 0xE64B0, "48 89 5C 24 10 48", "B8 00 01 00 00 C3")),
        };
        d.wm = W(0x1FA70F, "E8 1C E4 00 00", "E9 01 89 0C 00", 0x1FA714, 0x2C3015,
                 "C7 43 0C <DX> C7 43 10 <DY> E8 08 5B F4 FF E9 E7 76 F3 FF");
        v.push_back(d);
    }
    {
        Variant d;
        d.build = "22631"; d.name = "Windows 11 23H2"; d.fileVersionTag = "22631.6199";
        d.sites = {
            S("GetMouseCoord_Gate1", 0xE5D4A, "74 1E", "73 1E"),
            S("GetMouseCoord_Gate2", 0xE5D10, "75 16", "90 90"),
            S("ApplyAccelerationToDelta", 0xE5D31, "EB 1F", "EB 37"),
            WithExtra(S("ForceSensitivity1to1", 0x1FCBD4, "0F 84 BA 01 00 00", "0F 83 BA 01 00 00"),
                      S("GetNormalizedMouseSensitivityFactor", 0xE59C0, "48 89 5C 24 10 48", "B8 00 01 00 00 C3")),
        };
        d.wm = W(0x1F907F, "E8 1C E4 00 00", "E9 91 7F 0C 00", 0x1F9084, 0x2C1015,
                 "C7 43 0C <DX> C7 43 10 <DY> E8 78 64 F4 FF E9 57 80 F3 FF");
        v.push_back(d);
    }
    {
        Variant d;
        d.build = "26100"; d.name = "Windows 11 24H2"; d.fileVersionTag = "26100.6725";
        d.sites = {
            S("GetMouseCoord_Gate1", 0xBBD4F, "74 7D", "73 7D"),
            S("GetMouseCoord_Gate2", 0xBBD36, "75 5F", "90 90"),
            S("ApplyAccelerationToDelta", 0xBBDAF, "0F 84 DD 00 00 00", "0F 83 DD 00 00 00"),
            WithExtra(S("ForceSensitivity1to1", 0xBC034, "0F 84 72 02 00 00", "0F 83 72 02 00 00"),
                      S("GetNormalizedMouseSensitivityFactor", 0xBC2BC, "48 89 5C 24 08 48", "B8 00 01 00 00 C3")),
        };
        d.wm = W(0xE9D33, "E8 18 00 00 00", "E9 3D B3 15 00", 0xE9D38, 0x245075,
                 "C7 43 0C <DX> C7 43 10 <DY> E8 C8 4C EA FF E9 AB 4C EA FF");
        v.push_back(d);
    }
    {
        Variant d;
        d.build = "26300"; d.name = "Windows 11 26H2"; d.fileVersionTag = "26300.9807";
        d.sites = {
            S("GetMouseCoord_Gate1", 0x4DEF3, "0F 84 82 00 00 00", "0F 83 82 00 00 00"),
            S("GetMouseCoord_Gate2", 0x4DEDA, "75 69", "90 90"),
            S("ApplyAccelerationToDelta", 0x4DF5C, "0F 84 E8 00 00 00", "0F 83 E8 00 00 00"),
            WithExtra(S("ForceSensitivity1to1", 0x4E218, "0F 84 F2 02 00 00", "0F 83 F2 02 00 00"),
                      S("GetNormalizedMouseSensitivityFactor", 0x4E588, "48 89 5C 24 10 48", "B8 00 01 00 00 C3")),
        };
        d.wm = W(0x104432, "E8 0D 00 00 00", "E9 3E DC 14 00", 0x104437, 0x252075,
                 "C7 43 0C <DX> C7 43 10 <DY> E8 BC 23 EB FF E9 AA 23 EB FF");
        v.push_back(d);
    }
    {
        Variant d;
        d.build = "28000"; d.name = "Windows 11 26H1"; d.fileVersionTag = "28000.3501";
        d.sites = {
            S("GetMouseCoord_Gate1", 0x424D8, "0F 84 DD 01 00 00", "0F 83 DD 01 00 00"),
            S("GetMouseCoord_Gate2", 0x42698, "0F 84 08 01 00 00", "0F 83 08 01 00 00"),
            S("ApplyAccelerationToDelta", 0x42A58, "0F 84 83 00 00 00", "0F 83 83 00 00 00"),
            WithExtra(S("ForceSensitivity1to1", 0x42D71, "75 21", "90 90"),
                      S("GetNormalizedMouseSensitivityFactor", 0x43028, "40 53 48 83 EC 20", "B8 00 01 00 00 C3")),
        };
        d.wm = W(0xF0D54, "E8 1F 00 00 00", "E9 AC 83 15 00", 0xF0D59, 0x249105,
                 "C7 43 0C <DX> C7 43 10 <DY> E8 60 7C EA FF E9 3C 7C EA FF");
        v.push_back(d);
    }
    return v;
}


static void Logf(const char* fmt, ...) {
    char buf[4096];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n < 0) return;
    if ((size_t)n >= sizeof(buf) - 2) n = (int)sizeof(buf) - 2;
    if (n == 0 || buf[n - 1] != '\n') {
        buf[n++] = '\n';
        buf[n] = 0;
    }
    fputs(buf, stdout);
    fflush(stdout);
}


typedef LONG NTAPI NtQuerySystemInformationFn(ULONG, PVOID, ULONG, PULONG);
static NtQuerySystemInformationFn* g_NtQSI = nullptr;

constexpr ULONG SYSTEM_HANDLE_INFORMATION = 16;
constexpr ULONG SYSTEM_MODULE_INFORMATION = 11;

#define STATUS_INFO_LENGTH_MISMATCH 0xC0000004UL
#define STATUS_BUFFER_TOO_SMALL     0xC0000023UL

struct SYSTEM_HANDLE_TABLE_ENTRY_INFO {
    USHORT UniqueProcessId;
    USHORT CreatorBackTraceIndex;
    UCHAR  ObjectTypeIndex;
    UCHAR  HandleAttributes;
    USHORT HandleValue;
    PVOID  Object;
    ULONG  GrantedAccess;
    ULONG  Pad;
};
static_assert(sizeof(SYSTEM_HANDLE_TABLE_ENTRY_INFO) == 24, "handle entry size");

struct RTL_PROCESS_MODULE_INFORMATION {
    HANDLE Section;
    PVOID  MappedBase;
    PVOID  ImageBase;
    ULONG  ImageSize;
    ULONG  Flags;
    USHORT LoadOrderIndex;
    USHORT InitOrderIndex;
    USHORT LoadCount;
    USHORT OffsetToFileName;
    UCHAR  FullPathName[256];
};

struct SUPERFETCH_INFORMATION {
    ULONG Version;
    ULONG Magic;
    ULONG InfoClass;
    PVOID Data;
    ULONG Length;
};

struct TransEntry {
    uint64_t va;
    uint64_t pa;
};


static HANDLE g_hDrv = INVALID_HANDLE_VALUE;

constexpr ULONG ASUS_IOCTL_PHYSMAP = 0x80102040;
constexpr ULONG ASUS_IOCTL_PHYSUNMAP = 0x80102044;

struct PhysMapReq {
    uint64_t size;
    uint64_t phys;
    uint64_t section;
    uint64_t base;
    uint64_t obj;
};
static_assert(sizeof(PhysMapReq) == 40, "PhysMapReq size");

static bool DrvMap(uint64_t phys, uint64_t size, PhysMapReq* out) {
    PhysMapReq req;
    memset(&req, 0, sizeof(req));
    req.size = size;
    req.phys = phys;
    DWORD n = 0;
    if (!DeviceIoControl(g_hDrv, ASUS_IOCTL_PHYSMAP, &req, sizeof(req), &req, sizeof(req), &n, nullptr))
        return false;
    if (req.base == 0) return false;
    *out = req;
    return true;
}

static void DrvUnmap(const PhysMapReq& m) {
    PhysMapReq req = m;
    DWORD n = 0;
    DeviceIoControl(g_hDrv, ASUS_IOCTL_PHYSUNMAP, &req, sizeof(req), &req, sizeof(req), &n, nullptr);
}

constexpr uint64_t PTE_PRESENT = 1;
constexpr uint64_t PTE_PS = 0x80;
constexpr uint64_t PAGE_SIZE_4KB = 0x1000ULL;
constexpr uint64_t PAGE_SIZE_2MB = 0x200000ULL;
constexpr uint64_t PAGE_SIZE_1GB = 0x40000000ULL;
constexpr uint64_t PAGE_MASK_4KB = 0x000FFFFFFFFFF000ULL;
constexpr uint64_t PAGE_MASK_2MB = 0x000FFFFFFFE00000ULL;
constexpr uint64_t PAGE_MASK_1GB = 0x000FFFFFC0000000ULL;

static bool ProbePhysicalReadWrite(uint8_t* before, uint8_t* after) {
    PhysMapReq m;
    if (!DrvMap(0x1000, PAGE_SIZE_4KB, &m)) return false;
    volatile uint8_t* p = (volatile uint8_t*)(uintptr_t)m.base;
    uint8_t b = *p;
    *p = b;
    uint8_t b2 = *p;
    DrvUnmap(m);
    *before = b;
    *after = b2;
    return true;
}

static bool ReadPhys(uint64_t pa, void* dst, size_t n) {
    uint8_t* out = (uint8_t*)dst;
    while (n > 0) {
        uint64_t page = pa & ~0xFFFULL;
        size_t off = (size_t)(pa & 0xFFF);
        size_t chunk = std::min<size_t>(0x1000 - off, n);
        PhysMapReq m;
        if (!DrvMap(page, 0x1000, &m)) return false;
        memcpy(out, (const void*)(uintptr_t)(m.base + off), chunk);
        DrvUnmap(m);
        out += chunk;
        pa += chunk;
        n -= chunk;
    }
    return true;
}

static bool WritePhys(uint64_t pa, const void* src, size_t n) {
    const uint8_t* in = (const uint8_t*)src;
    while (n > 0) {
        uint64_t page = pa & ~0xFFFULL;
        size_t off = (size_t)(pa & 0xFFF);
        size_t chunk = std::min<size_t>(0x1000 - off, n);
        PhysMapReq m;
        if (!DrvMap(page, 0x1000, &m)) return false;
        memcpy((void*)(uintptr_t)(m.base + off), in, chunk);
        DrvUnmap(m);
        in += chunk;
        pa += chunk;
        n -= chunk;
    }
    return true;
}

static bool ReadPhys64(uint64_t pa, uint64_t* v) {
    return ReadPhys(pa, v, 8);
}

static bool WalkPT(uint64_t dtb, uint64_t va, uint64_t* pa) {
    static const int shifts[4] = {39, 30, 21, 12};
    uint64_t table = dtb & PAGE_MASK_4KB;
    for (int level = 0; level < 4; ++level) {
        uint64_t idx = (va >> shifts[level]) & 0x1FF;
        uint64_t pte = 0;
        if (!ReadPhys(table + idx * 8, &pte, 8)) return false;
        if (!(pte & PTE_PRESENT)) return false;
        if (level == 1 && (pte & PTE_PS)) {
            *pa = (pte & PAGE_MASK_1GB) | (va & (PAGE_SIZE_1GB - 1));
            return true;
        }
        if (level == 2 && (pte & PTE_PS)) {
            *pa = (pte & PAGE_MASK_2MB) | (va & (PAGE_SIZE_2MB - 1));
            return true;
        }
        if (level == 3) {
            *pa = (pte & PAGE_MASK_4KB) | (va & (PAGE_SIZE_4KB - 1));
            return true;
        }
        table = pte & PAGE_MASK_4KB;
    }
    return false;
}

static bool ReadVA(uint64_t cr3, uint64_t va, void* dst, size_t n) {
    uint8_t* out = (uint8_t*)dst;
    while (n > 0) {
        uint64_t pa;
        if (!WalkPT(cr3, va, &pa)) return false;
        size_t chunk = std::min<size_t>(0x1000 - (size_t)(va & 0xFFF), n);
        if (!ReadPhys(pa, out, chunk)) return false;
        out += chunk;
        va += chunk;
        n -= chunk;
    }
    return true;
}

static bool WriteVA(uint64_t cr3, uint64_t va, const void* src, size_t n) {
    const uint8_t* in = (const uint8_t*)src;
    while (n > 0) {
        uint64_t pa;
        if (!WalkPT(cr3, va, &pa)) return false;
        size_t chunk = std::min<size_t>(0x1000 - (size_t)(va & 0xFFF), n);
        if (!WritePhys(pa, in, chunk)) return false;
        in += chunk;
        va += chunk;
        n -= chunk;
    }
    return true;
}


constexpr ULONG SYSTEM_SUPERFETCH_INFORMATION = 79;
constexpr ULONG SUPERFETCH_MEMORY_RANGES_QUERY = 17;
constexpr ULONG SUPERFETCH_PFN_QUERY = 6;
constexpr ULONG SUPERFETCH_MAGIC = 0x6B756843;

static LONG SfQuery(ULONG infoClass, void* data, ULONG length, ULONG* returnLength) {
    SUPERFETCH_INFORMATION sfi;
    memset(&sfi, 0, sizeof(sfi));
    sfi.Version = 45;
    sfi.Magic = SUPERFETCH_MAGIC;
    sfi.InfoClass = infoClass;
    sfi.Data = data;
    sfi.Length = length;
    ULONG rl = 0;
    LONG st = g_NtQSI(SYSTEM_SUPERFETCH_INFORMATION, &sfi, sizeof(sfi), &rl);
    if (returnLength) *returnLength = rl;
    return st;
}

struct MmpfnIdentity {
    uint64_t u1;
    uint64_t pfn;
    uint64_t u2;
};
static_assert(sizeof(MmpfnIdentity) == 24, "MMPFN_IDENTITY size");

struct PfPfnPrioRequestHeader {
    ULONG Version;
    ULONG RequestFlags;
    uint64_t PfnCount;
    uint64_t MemInfo[22];
};
static_assert(sizeof(PfPfnPrioRequestHeader) == 192, "PF_PFN_PRIO_REQUEST header size");

static LONG g_sfLastStatus = 0;

static bool BuildSuperfetchMap(std::vector<TransEntry>& out) {
    out.clear();
    ULONG rl = 0;
    struct Probe2 { ULONG Version; ULONG Flags; ULONG RangeCount; } probe2 = {2, 0, 0};
    LONG st = SfQuery(SUPERFETCH_MEMORY_RANGES_QUERY, &probe2, sizeof(probe2), &rl);
    g_sfLastStatus = st;

    std::vector<uint8_t> ranges;
    int ver = 0;

    if ((ULONG)st == STATUS_BUFFER_TOO_SMALL && rl > 0) {
        ranges.resize(rl);
        memset(ranges.data(), 0, ranges.size());
        *(ULONG*)ranges.data() = 2;
        st = SfQuery(SUPERFETCH_MEMORY_RANGES_QUERY, ranges.data(), (ULONG)ranges.size(), nullptr);
        g_sfLastStatus = st;
        if (st == 0) ver = 2;
    }
    if (ver == 0) {
        struct Probe1 { ULONG Version; ULONG RangeCount; } probe1 = {1, 0};
        rl = 0;
        st = SfQuery(SUPERFETCH_MEMORY_RANGES_QUERY, &probe1, sizeof(probe1), &rl);
        g_sfLastStatus = st;
        if ((ULONG)st == STATUS_BUFFER_TOO_SMALL && rl > 0) {
            ranges.resize(rl);
            memset(ranges.data(), 0, ranges.size());
            *(ULONG*)ranges.data() = 1;
            st = SfQuery(SUPERFETCH_MEMORY_RANGES_QUERY, ranges.data(), (ULONG)ranges.size(), nullptr);
            g_sfLastStatus = st;
            if (st == 0) ver = 1;
        }
    }
    if (ver == 0 || ranges.size() < 16) return false;

    ULONG rangeCount = (ver == 2) ? *(ULONG*)(ranges.data() + 8) : *(ULONG*)(ranges.data() + 4);
    size_t rangesOff = 16;
    if (rangesOff + (size_t)rangeCount * 16 > ranges.size()) return false;

    out.reserve(1600000);

    for (ULONG i = 0; i < rangeCount; ++i) {
        uint64_t basePfn = *(uint64_t*)(ranges.data() + rangesOff + (size_t)i * 16);
        uint64_t pageCount = *(uint64_t*)(ranges.data() + rangesOff + (size_t)i * 16 + 8);
        if (pageCount == 0) continue;
        if (pageCount > (SIZE_MAX - sizeof(PfPfnPrioRequestHeader)) / sizeof(MmpfnIdentity)) continue;
        size_t cb = sizeof(PfPfnPrioRequestHeader) + (size_t)pageCount * sizeof(MmpfnIdentity);
        if (cb > 0x7FFFFFFFULL) continue;

        std::vector<uint8_t> req(cb);
        memset(req.data(), 0, cb);
        auto* hdr = (PfPfnPrioRequestHeader*)req.data();
        hdr->Version = 1;
        hdr->RequestFlags = 1;
        hdr->PfnCount = pageCount;
        auto* pages = (MmpfnIdentity*)(req.data() + sizeof(PfPfnPrioRequestHeader));
        for (uint64_t j = 0; j < pageCount; ++j)
            pages[j].pfn = basePfn + j;

        st = SfQuery(SUPERFETCH_PFN_QUERY, req.data(), (ULONG)cb, nullptr);
        g_sfLastStatus = st;
        if (st != 0) continue;

        for (uint64_t j = 0; j < pageCount; ++j) {
            uint64_t va = pages[j].u2;
            if (va != 0 && (va & 0xFFFF800000000000ULL)) {
                TransEntry e;
                e.va = va & ~0xFFFULL;
                e.pa = (basePfn + j) << 12;
                out.push_back(e);
            }
        }
    }

    std::sort(out.begin(), out.end(),
              [](const TransEntry& a, const TransEntry& b) { return a.va < b.va; });
    return !out.empty();
}

static bool SupTranslate(const std::vector<TransEntry>& map, uint64_t va, uint64_t* pa) {
    uint64_t key = va & ~0xFFFULL;
    auto it = std::lower_bound(map.begin(), map.end(), key,
                               [](const TransEntry& e, uint64_t k) { return e.va < k; });
    if (it != map.end() && it->va == key) {
        *pa = it->pa | (va & 0xFFFULL);
        return true;
    }
    return false;
}


static bool EnablePrivilege(const char* name) {
    HANDLE tok = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &tok))
        return false;
    LUID luid;
    if (!LookupPrivilegeValueA(nullptr, name, &luid)) { CloseHandle(tok); return false; }
    TOKEN_PRIVILEGES tp;
    memset(&tp, 0, sizeof(tp));
    tp.PrivilegeCount = 1;
    tp.Privileges[0].Luid = luid;
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    BOOL ok = AdjustTokenPrivileges(tok, FALSE, &tp, sizeof(tp), nullptr, nullptr);
    DWORD err = GetLastError();
    CloseHandle(tok);
    return ok && err == ERROR_SUCCESS;
}

static bool LeakEprocess(uint64_t* epSelf, uint64_t* epSys, const char** errMsg) {
    *epSelf = 0; *epSys = 0;
    DWORD pid = GetCurrentProcessId();
    HANDLE hSelf = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    HANDLE hSys = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, 4);
    if (hSelf == nullptr || hSys == nullptr) {
        if (errMsg) *errMsg = "OpenProcess failed";
        if (hSelf) CloseHandle(hSelf);
        if (hSys) CloseHandle(hSys);
        return false;
    }

    ULONG len = 0x1000000;
    std::vector<uint8_t> buf;
    LONG st = 0;
    for (int attempt = 0; attempt < 5; ++attempt) {
        buf.resize(len);
        ULONG ret = 0;
        st = g_NtQSI(SYSTEM_HANDLE_INFORMATION, buf.data(), (ULONG)buf.size(), &ret);
        if ((ULONG)st == STATUS_INFO_LENGTH_MISMATCH) {
            len = ret + 0x100000;
            continue;
        }
        break;
    }
    if (st != 0) {
        if (errMsg) *errMsg = "NtQuerySystemInformation(SystemHandleInformation) failed";
        CloseHandle(hSelf); CloseHandle(hSys);
        return false;
    }

    ULONG count = *(ULONG*)buf.data();
    auto* entries = (SYSTEM_HANDLE_TABLE_ENTRY_INFO*)(buf.data() + 8);
    USHORT usPid = (USHORT)(pid & 0xFFFF);
    USHORT usSelf = (USHORT)((uintptr_t)hSelf & 0xFFFF);
    USHORT usSys = (USHORT)((uintptr_t)hSys & 0xFFFF);
    for (ULONG i = 0; i < count; ++i) {
        const SYSTEM_HANDLE_TABLE_ENTRY_INFO& e = entries[i];
        if (e.UniqueProcessId != usPid) continue;
        if (e.HandleValue == usSelf) *epSelf = (uint64_t)(uintptr_t)e.Object;
        if (e.HandleValue == usSys) *epSys = (uint64_t)(uintptr_t)e.Object;
    }

    CloseHandle(hSelf);
    CloseHandle(hSys);
    if (*epSelf == 0 || *epSys == 0) {
        if (errMsg) *errMsg = "EPROCESS handle entry not found";
        return false;
    }
    return true;
}

static bool EndsWithI(const char* s, const char* suffix) {
    size_t ls = strlen(s), lx = strlen(suffix);
    if (ls < lx) return false;
    return _stricmp(s + ls - lx, suffix) == 0;
}

static bool FindModule(const char* fileName, uint64_t* base, uint32_t* size, std::string* path) {
    ULONG len = 0x100000;
    std::vector<uint8_t> buf;
    LONG st = 0;
    for (int attempt = 0; attempt < 5; ++attempt) {
        buf.resize(len);
        ULONG ret = 0;
        st = g_NtQSI(SYSTEM_MODULE_INFORMATION, buf.data(), (ULONG)buf.size(), &ret);
        if ((ULONG)st == STATUS_INFO_LENGTH_MISMATCH) { len = ret + 0x10000; continue; }
        break;
    }
    if (st != 0) return false;

    ULONG num = *(ULONG*)buf.data();
    auto* mods = (RTL_PROCESS_MODULE_INFORMATION*)(buf.data() + 8);
    for (ULONG i = 0; i < num; ++i) {
        const char* p = (const char*)mods[i].FullPathName;
        if (EndsWithI(p, fileName)) {
            *base = (uint64_t)(uintptr_t)mods[i].ImageBase;
            *size = mods[i].ImageSize;
            if (path) *path = p;
            return true;
        }
    }
    return false;
}

static bool ReadRegStr(const char* value, char* out, DWORD outSize) {
    DWORD sz = outSize;
    if (RegGetValueA(HKEY_LOCAL_MACHINE,
                     "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
                     value, RRF_RT_REG_SZ, nullptr, out, &sz) != ERROR_SUCCESS)
        return false;
    return true;
}

static bool ReadRegDword(const char* value, DWORD* out) {
    DWORD sz = sizeof(DWORD);
    return RegGetValueA(HKEY_LOCAL_MACHINE,
                        "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
                        value, RRF_RT_REG_DWORD, nullptr, out, &sz) == ERROR_SUCCESS;
}

static std::string HexStr(const uint8_t* v, size_t n) {
    static const char* d = "0123456789ABCDEF";
    std::string out;
    for (size_t i = 0; i < n; ++i) {
        if (i) out.push_back(' ');
        out.push_back(d[(v[i] >> 4) & 0xF]);
        out.push_back(d[v[i] & 0xF]);
    }
    return out;
}

static std::vector<uint8_t> BuildPayload(const char* tmpl, uint32_t dx, uint32_t dy) {
    std::vector<uint8_t> out;
    std::string s(tmpl);
    size_t pos = 0;
    while (pos < s.size()) {
        while (pos < s.size() && s[pos] == ' ') ++pos;
        if (pos >= s.size()) break;
        size_t end = s.find(' ', pos);
        if (end == std::string::npos) end = s.size();
        std::string tok = s.substr(pos, end - pos);
        pos = end;
        auto push32 = [&](uint32_t v) {
            out.push_back((uint8_t)(v & 0xFF));
            out.push_back((uint8_t)((v >> 8) & 0xFF));
            out.push_back((uint8_t)((v >> 16) & 0xFF));
            out.push_back((uint8_t)((v >> 24) & 0xFF));
        };
        if (tok == "<DX>") push32(dx);
        else if (tok == "<DY>") push32(dy);
        else out.push_back((uint8_t)(strtoul(tok.c_str(), nullptr, 16) & 0xFF));
    }
    return out;
}


struct RunResult {
    int applied = 0;
    int failed = 0;
    int skipped = 0;
    bool finished = false;
};

static void Finish(RunResult* r) {
    r->finished = true;
}

static bool SiteMatches(const Site& s, uint64_t cr3, uint64_t base) {
    uint8_t cur[32];
    if (!ReadVA(cr3, base + s.rva, cur, s.orig.size())) return false;
    if (memcmp(cur, s.orig.data(), s.orig.size()) != 0 &&
        memcmp(cur, s.patched.data(), s.patched.size()) != 0)
        return false;
    for (const Site& e : s.extra)
        if (!SiteMatches(e, cr3, base)) return false;
    return true;
}

static bool VariantMatches(const Variant& v, uint64_t cr3, uint64_t base) {
    for (const Site& s : v.sites)
        if (!SiteMatches(s, cr3, base)) return false;

    uint8_t cur[8];
    if (!ReadVA(cr3, base + v.wm.siteRva, cur, v.wm.origSite.size())) return false;
    if (memcmp(cur, v.wm.origSite.data(), v.wm.origSite.size()) != 0 &&
        memcmp(cur, v.wm.sitePatch.data(), v.wm.sitePatch.size()) != 0)
        return false;
    return true;
}

static const char* ApplyLabel(const char* name) {
    if (strcmp(name, "GetMouseCoord_Gate1") == 0) return "GetMouseCoord Gate 1 (jz -> jnb)";
    if (strcmp(name, "GetMouseCoord_Gate2") == 0) return "GetMouseCoord Gate 2 (jz -> jnb)";
    if (strcmp(name, "ApplyAccelerationToDelta") == 0) return "ApplyAccelerationToDelta (jz -> jnb)";
    if (strcmp(name, "ForceSensitivity1to1") == 0) return "Force sensitivity factor = 1:1 (jne -> nop)";
    return name;
}


static const wchar_t* kAsusServiceName = L"AsusBiosIoDrv64";
static const wchar_t* kAsusDriverPath = L"\\SystemRoot\\System32\\drivers\\AsusBiosIoDrv64.sys";

static DWORD EnsureAsusDriverFile() {
    wchar_t sysDir[MAX_PATH];
    GetSystemDirectoryW(sysDir, MAX_PATH);
    std::wstring dst = std::wstring(sysDir) + L"\\drivers\\AsusBiosIoDrv64.sys";
    if (GetFileAttributesW(dst.c_str()) != INVALID_FILE_ATTRIBUTES) return 0;

    wchar_t exePath[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) return ERROR_PATH_NOT_FOUND;
    std::wstring exeDir(exePath);
    size_t slash = exeDir.find_last_of(L"\\/");
    if (slash == std::wstring::npos) return ERROR_PATH_NOT_FOUND;
    exeDir.resize(slash);
    std::wstring src = exeDir + L"\\AsusBiosIoDrv64.sys";
    if (GetFileAttributesW(src.c_str()) != INVALID_FILE_ATTRIBUTES) {
        if (!CopyFileW(src.c_str(), dst.c_str(), FALSE)) return GetLastError();
        return 0;
    }

    HRSRC hr = FindResourceA(nullptr, MAKEINTRESOURCEA(100), RT_RCDATA);
    if (!hr) return ERROR_FILE_NOT_FOUND;
    DWORD sz = SizeofResource(nullptr, hr);
    HGLOBAL hg = LoadResource(nullptr, hr);
    const void* data = hg ? LockResource(hg) : nullptr;
    if (!data || sz == 0) return ERROR_FILE_NOT_FOUND;
    HANDLE h = CreateFileW(dst.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return GetLastError();
    DWORD written = 0;
    BOOL ok = WriteFile(h, data, sz, &written, nullptr);
    CloseHandle(h);
    if (!ok || written != sz) return ERROR_WRITE_FAULT;
    return 0;
}

static DWORD StartAsusDriverService() {
    DWORD fileErr = EnsureAsusDriverFile();
    if (fileErr != 0) return fileErr;

    SC_HANDLE scm = OpenSCManagerW(nullptr, nullptr,
                                   SC_MANAGER_CONNECT | SC_MANAGER_CREATE_SERVICE);
    if (!scm) return GetLastError();

    SC_HANDLE svc = OpenServiceW(scm, kAsusServiceName,
                                 SERVICE_START | SERVICE_QUERY_STATUS | SERVICE_CHANGE_CONFIG);
    if (!svc) {
        DWORD err = GetLastError();
        if (err != ERROR_SERVICE_DOES_NOT_EXIST) {
            CloseServiceHandle(scm);
            return err;
        }
        svc = CreateServiceW(scm, kAsusServiceName, kAsusServiceName,
                             SERVICE_START | SERVICE_QUERY_STATUS,
                             SERVICE_KERNEL_DRIVER, SERVICE_DEMAND_START, SERVICE_ERROR_NORMAL,
                             kAsusDriverPath, nullptr, nullptr, nullptr, nullptr, nullptr);
        if (!svc) {
            DWORD e = GetLastError();
            CloseServiceHandle(scm);
            return e;
        }
    }

    DWORD result = 0;
    if (!StartServiceW(svc, 0, nullptr)) {
        DWORD err = GetLastError();
        if (err == ERROR_SERVICE_ALREADY_RUNNING) {
            result = 0;
        } else if (err == ERROR_SERVICE_DISABLED) {
            ChangeServiceConfigW(svc, SERVICE_NO_CHANGE, SERVICE_DEMAND_START,
                                 SERVICE_NO_CHANGE, nullptr, nullptr, nullptr, nullptr,
                                 nullptr, nullptr, nullptr);
            if (!StartServiceW(svc, 0, nullptr)) result = GetLastError();
        } else {
            result = err;
        }
    }

    if (result == 0) {
        bool running = false;
        for (int i = 0; i < 100; ++i) {
            SERVICE_STATUS_PROCESS ssp;
            DWORD needed = 0;
            if (!QueryServiceStatusEx(svc, SC_STATUS_PROCESS_INFO, (LPBYTE)&ssp,
                                      sizeof(ssp), &needed))
                break;
            if (ssp.dwCurrentState == SERVICE_RUNNING) { running = true; break; }
            if (ssp.dwCurrentState == SERVICE_STOPPED) break;
            Sleep(50);
        }
        if (!running) result = ERROR_SERVICE_NOT_ACTIVE;
    }

    CloseServiceHandle(svc);
    CloseServiceHandle(scm);
    return result;
}

static DWORD WINAPI WorkerProc(LPVOID) {
    RunResult res;

    if (EnablePrivilege("SeDebugPrivilege"))
        Logf("[+] SeDebugPrivilege enabled");
    else
        Logf("[!] SeDebugPrivilege not enabled");
    if (EnablePrivilege("SeProfileSingleProcessPrivilege"))
        Logf("[+] SeProfileSingleProcessPrivilege enabled");
    else
        Logf("[!] SeProfileSingleProcessPrivilege not enabled");

    char build[32] = {0};
    char disp[64] = {0};
    DWORD ubr = 0;
    if (!ReadRegStr("CurrentBuildNumber", build, sizeof(build))) strcpy(build, "0");
    ReadRegStr("DisplayVersion", disp, sizeof(disp));
    ReadRegDword("UBR", &ubr);
    Logf("[*] Windows Build: %s", build);
    Logf("    Windows version: %s (UBR %lu)", disp, ubr);
    {
        char exePath[MAX_PATH];
        DWORD len = GetModuleFileNameA(nullptr, exePath, MAX_PATH);
        if (len > 0 && len < MAX_PATH) SetConsoleTitleA(exePath);
    }

    Logf("[*] Leaking kernel objects...");
    uint64_t epSelf = 0, epSys = 0;
    const char* leakErr = nullptr;
    if (!LeakEprocess(&epSelf, &epSys, &leakErr)) {
        Logf("[!] Failed to leak kernel objects: %s", leakErr ? leakErr : "unknown");
        Finish(&res);
        return 0;
    }
    Logf("[+] System EPROCESS: 0x%llx", (unsigned long long)epSys);
    Logf("[+] Current EPROCESS: 0x%llx", (unsigned long long)epSelf);

    Logf("[*] Checking ASUS driver...");
    g_hDrv = CreateFileA("\\\\.\\ASUSBIOSIO", GENERIC_READ | GENERIC_WRITE,
                         FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0,
                         nullptr);
    if (g_hDrv == INVALID_HANDLE_VALUE) {
        DWORD devErr = GetLastError();
        Logf("[*] ASUS driver not loaded (error %lu) - starting AsusBiosIoDrv64 service...", devErr);
        DWORD svcErr = StartAsusDriverService();
        if (svcErr == 0) {
            Logf("[+] AsusBiosIoDrv64 service started");
            g_hDrv = CreateFileA("\\\\.\\ASUSBIOSIO", GENERIC_READ | GENERIC_WRITE,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0,
                                 nullptr);
        } else {
            Logf("[!] Failed to start AsusBiosIoDrv64 service (error %lu)", svcErr);
        }
        if (g_hDrv == INVALID_HANDLE_VALUE) {
            Logf("[!] ASUSIo.hDevice: INVALID (error %lu)", devErr);
            Finish(&res);
            return 0;
        }
    }
    Logf("[*] ASUSIo.hDevice: 0x%016llX (VALID)", (unsigned long long)(uintptr_t)g_hDrv);

    {
        uint8_t before = 0, after = 0;
        if (ProbePhysicalReadWrite(&before, &after)) {
            if (before == after)
                Logf("[*] Physical R/W smoke test: OK (0x%02X -> 0x%02X)", before, after);
            else
                Logf("[!] Physical R/W smoke test: FAILED (0x%02X -> 0x%02X)", before, after);
        } else {
            Logf("[!] Physical R/W smoke test: FAILED (map error)");
            Finish(&res);
            return 0;
        }
    }

    Logf("[*] Initializing superfetch memory map...");
    std::vector<TransEntry> smap;
    if (!BuildSuperfetchMap(smap)) {
        Logf("[!] Superfetch memory map initialization failed (status 0x%08X)",
             (unsigned)g_sfLastStatus);
        Finish(&res);
        return 0;
    }
    Logf("[+] Superfetch memory map initialized with %llu translations",
         (unsigned long long)smap.size());

    Logf("[*] Phase 1: Bootstrapping System CR3...");
    Logf("    System EPROCESS VA: 0x%llx", (unsigned long long)epSys);
    Logf("    Target: EPROCESS+0x28 (DirectoryTableBase)");
    uint64_t pa28 = 0;
    if (!SupTranslate(smap, epSys + 0x28, &pa28)) {
        Logf("[!] Superfetch translation for System EPROCESS+0x28 failed");
        Finish(&res);
        return 0;
    }
    Logf("[*] EPROCESS+0x28 PA: 0x%llx", (unsigned long long)pa28);
    uint64_t rawDtb = 0;
    if (!ReadPhys64(pa28, &rawDtb)) {
        Logf("[!] Failed to read System DTB");
        Finish(&res);
        return 0;
    }
    uint64_t sysCr3 = rawDtb & ~0xFFFULL;
    Logf("[+] System CR3: 0x%llx (raw DTB: 0x%llx)",
         (unsigned long long)sysCr3, (unsigned long long)rawDtb);

    uint64_t epSysPa = 0;
    if (!WalkPT(sysCr3, epSys, &epSysPa)) {
        Logf("[!] Page walk failed for System EPROCESS");
        Finish(&res);
        return 0;
    }
    uint8_t hdr[8] = {0};
    ReadPhys(epSysPa, hdr, 8);
    Logf("[*] Validation: EPROCESS[0:8] via page walk = %02X %02X %02X %02X %02X %02X %02X %02X",
         hdr[0], hdr[1], hdr[2], hdr[3], hdr[4], hdr[5], hdr[6], hdr[7]);
    if (hdr[0] == 0x03)
        Logf("[+] Validation OK: DISPATCHER_HEADER.Type = 0x03 (Process)");
    else {
        Logf("[!] Validation failed: unexpected DISPATCHER_HEADER.Type = 0x%02X", hdr[0]);
        Finish(&res);
        return 0;
    }

    Logf("[*] Phase 2: Bootstrapping Session CR3...");
    Logf("    Current EPROCESS VA: 0x%llx", (unsigned long long)epSelf);
    uint64_t pa28b = 0;
    if (!WalkPT(sysCr3, epSelf + 0x28, &pa28b)) {
        Logf("[!] Page walk failed for Current EPROCESS+0x28");
        Finish(&res);
        return 0;
    }
    Logf("[*] EPROCESS+0x28 PA (via system CR3): 0x%llx", (unsigned long long)pa28b);
    uint64_t rawDtb2 = 0;
    if (!ReadPhys64(pa28b, &rawDtb2)) {
        Logf("[!] Failed to read Session DTB");
        Finish(&res);
        return 0;
    }
    uint64_t sessCr3 = rawDtb2 & ~0xFFFULL;
    Logf("[+] Session CR3: 0x%llx (raw DTB: 0x%llx)",
         (unsigned long long)sessCr3, (unsigned long long)rawDtb2);

    uint64_t epSelfPa = 0;
    if (WalkPT(sessCr3, epSelf, &epSelfPa) && (epSelfPa & ~0xFFFULL) == ((pa28b - 0x28) & ~0xFFFULL))
        Logf("[+] Session CR3 validated (maps our EPROCESS)");
    else
        Logf("[!] Session CR3 validation failed");

    uint64_t wbase = 0;
    uint32_t wsize = 0;
    std::string wpath;
    if (!FindModule("win32kbase.sys", &wbase, &wsize, &wpath)) {
        Logf("[!] win32kbase.sys not found in SystemModuleInformation");
        Finish(&res);
        return 0;
    }
    Logf("[*] win32kbase.sys @ 0x%llx", (unsigned long long)wbase);

    uint8_t mz[2] = {0};
    if (!ReadVA(sessCr3, wbase, mz, 2)) {
        Logf("[!] Failed to read MZ header via session CR3");
        Finish(&res);
        return 0;
    }
    if (mz[0] == 'M' && mz[1] == 'Z')
        Logf("[*] MZ header read: OK (got 4D 5A)");
    else
        Logf("[!] MZ header read: unexpected (%02X %02X)", mz[0], mz[1]);
    if (mz[0] == 'M' && mz[1] == 'Z')
        Logf("[+] Session-space translation validated (MZ header OK)");

    std::vector<Variant> variants = MakeVariants();
    const Variant* def = nullptr;
    for (const Variant& v : variants) {
        if (_stricmp(v.build, build) != 0) continue;
        if (VariantMatches(v, sessCr3, wbase)) { def = &v; break; }
    }
    if (def == nullptr) {
        for (const Variant& v : variants) {
            if (VariantMatches(v, sessCr3, wbase)) { def = &v; break; }
        }
    }

    Logf("[*] Applying patches for build %s...", build);
    if (def == nullptr) {
        Logf("[!] No patch set matches the loaded win32kbase.sys (unknown version/UBR)");
        Finish(&res);
        return 0;
    }
    Logf("    patch set: %s (%s)", def->fileVersionTag, def->name);

    for (const Site& s : def->sites) {
        const char* label = ApplyLabel(s.name);
        uint64_t va = wbase + s.rva;
        size_t n = s.orig.size();
        uint8_t cur[32] = {0};
        int changed = 0;
        bool failed = false;

        if (!ReadVA(sessCr3, va, cur, n)) {
            Logf("[x] %s @ 0x%x: read failed", label, s.rva);
            ++res.failed;
            continue;
        }
        if (memcmp(cur, s.patched.data(), n) == 0) {
            Logf("[=] %s @ 0x%x: already patched (skipped)", label, s.rva);
        } else if (memcmp(cur, s.orig.data(), n) != 0) {
            Logf("[x] %s @ 0x%x: unexpected bytes %s", label, s.rva, HexStr(cur, n).c_str());
            ++res.failed;
            continue;
        } else {
            Logf("[*] Applying: %s", label);
            Logf("    Target: 0x%llx (RVA 0x%x, %u bytes)",
                 (unsigned long long)va, s.rva, (unsigned)n);
            Logf("    Current:  %s", HexStr(cur, n).c_str());
            Logf("    [+] Original bytes verified");

            uint64_t pa = 0;
            if (!WalkPT(sessCr3, va, &pa)) {
                Logf("    [x] Page walk failed for 0x%llx", (unsigned long long)va);
                ++res.failed;
                continue;
            }
            Logf("[*] Write: VA 0x%llx -> PA 0x%llx (%u bytes)",
                 (unsigned long long)va, (unsigned long long)pa, (unsigned)n);
            if (!WriteVA(sessCr3, va, s.patched.data(), n) ||
                !ReadVA(sessCr3, va, cur, n) ||
                memcmp(cur, s.patched.data(), n) != 0) {
                Logf("    [x] Write/verify failed");
                ++res.failed;
                continue;
            }
            Logf("    [+] Verified OK");
            Logf("    [+] PATCH SUCCESS: %s", label);
            changed = 1;
        }

        for (const Site& z : s.extra) {
            uint64_t zva = wbase + z.rva;
            size_t zn = z.orig.size();
            uint8_t zcur[32] = {0};

            if (!ReadVA(sessCr3, zva, zcur, zn)) {
                Logf("    [x] %s: read failed", z.name);
                failed = true;
            } else if (memcmp(zcur, z.patched.data(), zn) == 0) {
                Logf("    [=] %s @ 0x%x: already patched (skipped)", z.name, z.rva);
            } else if (memcmp(zcur, z.orig.data(), zn) != 0) {
                Logf("    [x] %s @ 0x%x: unexpected bytes %s",
                     z.name, z.rva, HexStr(zcur, zn).c_str());
                failed = true;
            } else {
                Logf("    [*] %s (neutralize, return 0x100)", z.name);
                Logf("        Target: 0x%llx (RVA 0x%x, %u bytes)",
                     (unsigned long long)zva, z.rva, (unsigned)zn);
                Logf("        Current:  %s", HexStr(zcur, zn).c_str());
                Logf("        [+] Original bytes verified");

                uint64_t zpa = 0;
                if (!WalkPT(sessCr3, zva, &zpa)) {
                    Logf("        [x] Page walk failed for 0x%llx", (unsigned long long)zva);
                    failed = true;
                } else {
                    Logf("    [*] Write: VA 0x%llx -> PA 0x%llx (%u bytes)",
                         (unsigned long long)zva, (unsigned long long)zpa, (unsigned)zn);
                    if (!WriteVA(sessCr3, zva, z.patched.data(), zn) ||
                        !ReadVA(sessCr3, zva, zcur, zn) ||
                        memcmp(zcur, z.patched.data(), zn) != 0) {
                        Logf("        [x] Write/verify failed");
                        failed = true;
                    } else {
                        Logf("        [+] Verified OK");
                        Logf("        [+] PATCH SUCCESS: %s neutralized", z.name);
                        changed = 1;
                    }
                }
            }
        }

        if (failed) ++res.failed;
        else if (changed) ++res.applied;
        else ++res.skipped;
    }

    {
        const WmInfo& w = def->wm;
        uint64_t siteVa = wbase + w.siteRva;
        uint64_t caveVa = wbase + w.caveRva;
        uint64_t resumeVa = wbase + w.resumeRva;
        uint8_t cur[24] = {0};
        uint8_t caveCur[24] = {0};
        bool siteAlready = false;
        if (ReadVA(sessCr3, siteVa, cur, w.origSite.size())) {
            if (memcmp(cur, w.sitePatch.data(), w.origSite.size()) == 0)
                siteAlready = true;
        }
        bool caveZero = false;
        if (ReadVA(sessCr3, caveVa, caveCur, 24)) {
            caveZero = true;
            for (int i = 0; i < 24; ++i)
                if (caveCur[i] != 0xCC) { caveZero = false; break; }
        }

        if (siteAlready) {
            Logf("[=] Writeback Patch (WM_INPUT delta override): already patched (skipped)");
            ++res.skipped;
        } else {
            Logf("[*] Applying Writeback Patch (WM_INPUT delta override)");
            Logf("    Site: 0x%llx  Cave: 0x%llx  Resume: 0x%llx",
                 (unsigned long long)siteVa, (unsigned long long)caveVa,
                 (unsigned long long)resumeVa);

            if (memcmp(cur, w.origSite.data(), w.origSite.size()) != 0) {
                Logf("    [x] Site bytes unexpected: %s", HexStr(cur, w.origSite.size()).c_str());
                ++res.failed;
            } else if (!caveZero) {
                Logf("    [x] Cave is not free (not 0xCC)");
                ++res.failed;
            } else {
                Logf("    [+] Site and cave verified");
                std::vector<uint8_t> payload = BuildPayload(w.payloadTemplate, 0, 0);
                if (payload.size() != 24) {
                    Logf("    [x] payload is %u bytes (expected 24)", (unsigned)payload.size());
                    ++res.failed;
                } else {
                    uint64_t cavePa = 0, sitePa = 0;
                    bool ok = WalkPT(sessCr3, caveVa, &cavePa) &&
                              WalkPT(sessCr3, siteVa, &sitePa);
                    if (!ok) {
                        Logf("    [x] Page walk failed");
                        ++res.failed;
                    } else {
                        Logf("[*] Write: VA 0x%llx -> PA 0x%llx (24 bytes)",
                             (unsigned long long)caveVa, (unsigned long long)cavePa);
                        uint8_t v1[24] = {0}, v2[8] = {0};
                        bool wok = WriteVA(sessCr3, caveVa, payload.data(), 24) &&
                                   ReadVA(sessCr3, caveVa, v1, 24) &&
                                   memcmp(v1, payload.data(), 24) == 0;
                        if (!wok) {
                            Logf("    [x] Write/verify failed");
                            ++res.failed;
                        } else {
                            Logf("    [+] Verified OK");
                            Logf("    [+] Cave written");
                            Logf("[*] Write: VA 0x%llx -> PA 0x%llx (%u bytes)",
                                 (unsigned long long)siteVa, (unsigned long long)sitePa,
                                 (unsigned)w.sitePatch.size());
                            bool sok = WriteVA(sessCr3, siteVa, w.sitePatch.data(),
                                               w.sitePatch.size()) &&
                                       ReadVA(sessCr3, siteVa, v2, w.sitePatch.size()) &&
                                       memcmp(v2, w.sitePatch.data(), w.sitePatch.size()) == 0;
                            if (!sok) {
                                Logf("    [x] Write/verify failed");
                                ++res.failed;
                            } else {
                                Logf("    [+] Verified OK");
                                Logf("    [+] WRITEBACK ACTIVE");
                                ++res.applied;
                            }
                        }
                    }
                }
            }
        }
    }

    Logf("  Applied:  %d", res.applied);
    Logf("  Failed:   %d", res.failed);
    Logf("  Skipped:  %d", res.skipped);
    Logf("[+] Done.");

    Finish(&res);
    return 0;
}


constexpr wchar_t STARTUP_INSTALL_DIR[] = L"C:\\Windows\\AccelFix";
constexpr wchar_t STARTUP_NAME[] = L"AccelFix";
constexpr wchar_t RUN_KEY[] = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr wchar_t UAC_POLICY_KEY[] = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\System";

static std::string NarrowUtf8(const wchar_t* w) {
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
    std::string s(n > 0 ? (size_t)(n - 1) : 0, '\0');
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, w, -1, &s[0], n, nullptr, nullptr);
    return s;
}

static bool IsUacEnabled() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, UAC_POLICY_KEY, L"EnableLUA", RRF_RT_REG_DWORD,
                     nullptr, &value, &size) != ERROR_SUCCESS)
        return true;
    return value != 0;
}

static int InstallStartup() {
    wchar_t exePathBuf[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, exePathBuf, MAX_PATH);
    if (len == 0 || len >= MAX_PATH) {
        printf("error: could not determine this exe's path\n");
        return 1;
    }

    std::wstring exePath(exePathBuf);
    size_t slash = exePath.find_last_of(L"\\/");
    std::wstring exeName = (slash == std::wstring::npos) ? exePath : exePath.substr(slash + 1);

    if (!CreateDirectoryW(STARTUP_INSTALL_DIR, nullptr)) {
        DWORD e = GetLastError();
        if (e != ERROR_ALREADY_EXISTS) {
            printf("error: could not create %s (error %lu)\n",
                   NarrowUtf8(STARTUP_INSTALL_DIR).c_str(), e);
            return 1;
        }
    }
    std::wstring installedExe = std::wstring(STARTUP_INSTALL_DIR) + L"\\" + exeName;

    if (_wcsicmp(exePath.c_str(), installedExe.c_str()) != 0) {
        if (!CopyFileW(exePath.c_str(), installedExe.c_str(), FALSE)) {
            printf("error: could not copy %s to %s (error %lu)\n",
                   NarrowUtf8(exePath.c_str()).c_str(),
                   NarrowUtf8(STARTUP_INSTALL_DIR).c_str(), GetLastError());
            return 1;
        }
    }

    std::wstring command = L"\"" + installedExe + L"\" -silent";
    LSTATUS result = RegSetKeyValueW(HKEY_LOCAL_MACHINE, RUN_KEY, STARTUP_NAME, REG_SZ,
                                     command.c_str(),
                                     (DWORD)((command.size() + 1) * sizeof(wchar_t)));
    if (result != ERROR_SUCCESS) {
        printf("Failed to create the Registry Run entry (error %ld).\n", result);
        return 1;
    }
    printf("Installed to %s and created Registry Run entry \"AccelFix\": runs at logon with -silent.\n",
           NarrowUtf8(STARTUP_INSTALL_DIR).c_str());

    if (IsUacEnabled()) {
        const DWORD disabled = 0;
        LSTATUS uacResult = RegSetKeyValueW(HKEY_LOCAL_MACHINE, UAC_POLICY_KEY, L"EnableLUA",
                                            REG_DWORD, &disabled, sizeof(disabled));
        if (uacResult == ERROR_SUCCESS) {
            printf("UAC disabled so the entry can start as admin at logon. Restart your PC for this to take effect.\n");
        } else {
            printf("Failed to disable UAC (error %ld), so Windows will not start the entry as admin at logon.\n",
                   uacResult);
            return 1;
        }
    }
    return 0;
}

static int RemoveStartup() {
    int rc = 0;

    LSTATUS runResult = RegDeleteKeyValueW(HKEY_LOCAL_MACHINE, RUN_KEY, STARTUP_NAME);
    if (runResult == ERROR_SUCCESS) {
        printf("Removed the Registry Run entry \"AccelFix\".\n");
    } else if (runResult == ERROR_FILE_NOT_FOUND) {
        printf("No Registry Run entry \"AccelFix\" was found.\n");
    } else {
        printf("Failed to remove the Registry Run entry (error %ld).\n", runResult);
        rc = 1;
    }

    std::wstring installedExe = std::wstring(STARTUP_INSTALL_DIR) + L"\\AccelFix.exe";
    if (GetFileAttributesW(installedExe.c_str()) != INVALID_FILE_ATTRIBUTES) {
        wchar_t selfPath[MAX_PATH];
        DWORD n = GetModuleFileNameW(nullptr, selfPath, MAX_PATH);
        bool isSelf = (n > 0 && _wcsicmp(selfPath, installedExe.c_str()) == 0);

        if (isSelf) {
            if (MoveFileExW(installedExe.c_str(), nullptr, MOVEFILE_DELAY_UNTIL_REBOOT))
                printf("Scheduled %s for deletion at reboot (it is the running exe).\n",
                       NarrowUtf8(installedExe.c_str()).c_str());
            else {
                printf("Failed to schedule %s for deletion (error %lu).\n",
                       NarrowUtf8(installedExe.c_str()).c_str(), GetLastError());
                rc = 1;
            }
        } else if (DeleteFileW(installedExe.c_str())) {
            printf("Removed %s.\n", NarrowUtf8(installedExe.c_str()).c_str());
        } else {
            printf("Failed to remove %s (error %lu).\n",
                   NarrowUtf8(installedExe.c_str()).c_str(), GetLastError());
            rc = 1;
        }
    } else {
        printf("No installed copy found at %s.\n", NarrowUtf8(STARTUP_INSTALL_DIR).c_str());
    }

    if (!RemoveDirectoryW(STARTUP_INSTALL_DIR)) {
        DWORD e = GetLastError();
        if (e == ERROR_DIR_NOT_EMPTY) {
            printf("Could not remove %s: directory is not empty (error %lu).\n",
                   NarrowUtf8(STARTUP_INSTALL_DIR).c_str(), e);
            rc = 1;
        } else if (e != ERROR_FILE_NOT_FOUND && e != ERROR_PATH_NOT_FOUND) {
            printf("Failed to remove %s (error %lu).\n",
                   NarrowUtf8(STARTUP_INSTALL_DIR).c_str(), e);
            rc = 1;
        }
    }
    return rc;
}


static bool g_silent = false;
static bool g_startup = false;
static bool g_removeStartup = false;

static void ParseArgs(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        if (_stricmp(argv[i], "-silent") == 0) g_silent = true;
        else if (_stricmp(argv[i], "-startup") == 0) g_startup = true;
        else if (_stricmp(argv[i], "-remove-startup") == 0 || _stricmp(argv[i], "-unstartup") == 0)
            g_removeStartup = true;
    }
}

int main(int argc, char** argv) {
    ParseArgs(argc, argv);
    if (g_removeStartup) return RemoveStartup();
    if (g_startup) return InstallStartup();

    g_NtQSI = (NtQuerySystemInformationFn*)GetProcAddress(
        GetModuleHandleA("ntdll.dll"), "NtQuerySystemInformation");
    if (!g_NtQSI) {
        fprintf(stderr, "NtQuerySystemInformation not found\n");
        return 1;
    }

    WorkerProc(nullptr);

    if (g_hDrv != INVALID_HANDLE_VALUE) { CloseHandle(g_hDrv); g_hDrv = INVALID_HANDLE_VALUE; }

    if (!g_silent) {
        printf("\nPress any key to exit...");
        fflush(stdout);
        _getch();
    }
    return 0;
}
