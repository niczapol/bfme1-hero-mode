// Read-only compatibility check for BFME 1.03 and Hero Mode 7c2.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>
#include <filesystem>
#include <algorithm>
#include <array>
#include <cwctype>
#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>
#include <stdexcept>
#include "selected_profile.h"
namespace fs = std::filesystem;
static void require(bool b, const std::string &s) {
    if (!b)
        throw std::runtime_error(s);
}
static std::string lower(std::string s) {
    for (char &c : s) {
        require((unsigned char)c >= 32 && (unsigned char)c < 127, "Non-ASCII archive entry");
        if (c == '/')
            c = '\\';
        if (c >= 'A' && c <= 'Z')
            c += 32;
    }
    return s;
}
struct File {
    HANDLE h = INVALID_HANDLE_VALUE;
    uint64_t size = 0;
    explicit File(const fs::path &p) {
        DWORD attributes = GetFileAttributesW(p.c_str());
        require(attributes != INVALID_FILE_ATTRIBUTES,
                "Missing required file: " + p.filename().string());
        require(!(attributes & FILE_ATTRIBUTE_REPARSE_POINT), "Reparse file refused");
        h = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                        FILE_ATTRIBUTE_NORMAL, nullptr);
        require(h != INVALID_HANDLE_VALUE, "Cannot open required file");
        LARGE_INTEGER n{};
        if (!GetFileSizeEx(h, &n) || n.QuadPart < 0) {
            CloseHandle(h);
            h = INVALID_HANDLE_VALUE;
            throw std::runtime_error("File size unavailable");
        }
        size = n.QuadPart;
    }
    ~File() {
        if (h != INVALID_HANDLE_VALUE)
            CloseHandle(h);
    }
    File(const File &) = delete;
    void read(uint64_t offset, void *buffer, DWORD count) {
        require(offset <= size && count <= size - offset, "Truncated file");
        LARGE_INTEGER p{};
        p.QuadPart = offset;
        DWORD got = 0;
        require(SetFilePointerEx(h, p, nullptr, FILE_BEGIN) &&
                    ReadFile(h, buffer, count, &got, nullptr) && got == count,
                "File read failed");
    }
};
struct Sha {
    BCRYPT_ALG_HANDLE algorithm = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    Sha() {
        require(BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) >= 0,
                "SHA256 unavailable");
        if (BCryptCreateHash(algorithm, &hash, nullptr, 0, nullptr, 0, 0) < 0) {
            BCryptCloseAlgorithmProvider(algorithm, 0);
            algorithm = nullptr;
            throw std::runtime_error("SHA256 create failed");
        }
    }
    ~Sha() {
        if (hash)
            BCryptDestroyHash(hash);
        if (algorithm)
            BCryptCloseAlgorithmProvider(algorithm, 0);
    }
};
static std::string digest(File &f, uint64_t offset, uint64_t length) {
    require(offset <= f.size && length <= f.size - offset, "Invalid hashed range");
    Sha h;
    std::array<unsigned char, 65536> b{};
    while (length) {
        DWORD n = (DWORD)std::min<uint64_t>(length, b.size());
        f.read(offset, b.data(), n);
        require(BCryptHashData(h.hash, b.data(), n, 0) >= 0, "SHA256 update failed");
        offset += n;
        length -= n;
    }
    std::array<unsigned char, 32> out{};
    require(BCryptFinishHash(h.hash, out.data(), (ULONG)out.size(), 0) >= 0,
            "SHA256 finish failed");
    std::string s;
    const char *digits = "0123456789abcdef";
    for (auto v : out) {
        s += digits[v >> 4];
        s += digits[v & 15];
    }
    return s;
}
static void exact(const fs::path &p, const char *expected) {
    File f(p);
    require(digest(f, 0, f.size) == expected, "Hash mismatch: " + p.filename().string());
}
static uint32_t be(const unsigned char *b) {
    return uint32_t(b[0]) << 24 | uint32_t(b[1]) << 16 | uint32_t(b[2]) << 8 | b[3];
}
static uint32_t le(const unsigned char *b) {
    return uint32_t(b[3]) << 24 | uint32_t(b[2]) << 16 | uint32_t(b[1]) << 8 | b[0];
}
struct Version {
    std::string archive;
    uint64_t bytes;
    std::string sha;
    bool operator==(const Version &x) const {
        return archive == x.archive && bytes == x.bytes && sha == x.sha;
    }
};
static void archive(const fs::path &path, std::map<std::string, std::vector<Version>> &versions) {
    File f(path);
    unsigned char h[16];
    f.read(0, h, 16);
    require(std::string((char *)h, 4) == "BIGF" || std::string((char *)h, 4) == "BIG4",
            "Not a BIG archive");
    uint32_t count = be(h + 8), end = be(h + 12);
    require(le(h + 4) == f.size && end >= 16 && end <= f.size && count <= 1000000,
            "Invalid BIG header");
    uint64_t cursor = 16;
    std::set<std::string> names;
    std::vector<std::pair<uint64_t, uint64_t>> ranges;
    for (uint32_t i = 0; i < count; i++) {
        unsigned char n[8];
        require(cursor + 8 <= end, "BIG index overflow");
        f.read(cursor, n, 8);
        cursor += 8;
        uint64_t off = be(n), size = be(n + 4);
        std::string name;
        bool terminated = false;
        while (cursor < end && name.size() <= 4096) {
            char c;
            f.read(cursor++, &c, 1);
            if (!c) {
                terminated = true;
                break;
            }
            name += c;
        }
        require(terminated && !name.empty(), "Invalid BIG name");
        name = lower(name);
        require(names.insert(name).second, "Duplicate BIG name");
        require(name != "asset.dat", "Extra catalog inside BIG refused");
        require(off >= end && off <= f.size && size <= f.size - off, "BIG data out of bounds");
        if (size)
            ranges.push_back({off, off + size});
        if (versions.count(name))
            versions[name].push_back({path.filename().string(), size, digest(f, off, size)});
    }
    require(cursor == end, "BIG index trailing bytes");
    std::sort(ranges.begin(), ranges.end());
    for (size_t i = 1; i < ranges.size(); i++)
        require(ranges[i - 1].second <= ranges[i].first, "Overlapping BIG entries");
}
static fs::path self() {
    std::vector<wchar_t> b(32768);
    DWORD n = GetModuleFileNameW(nullptr, b.data(), (DWORD)b.size());
    require(n > 0 && n < b.size(), "Cannot locate package");
    return fs::path(std::wstring(b.data(), n)).parent_path();
}
static void validate(const fs::path &game) {
    require(fs::is_directory(game), "Choose an existing game folder");
    require(!(GetFileAttributesW(game.c_str()) & FILE_ATTRIBUTE_REPARSE_POINT),
            "Reparse game root refused");
    for (const auto &row : payload)
        exact(self() / row.name, row.sha);
    exact(game / L"game.dat", game_sha);
    exact(game / L"asset.dat", catalog_sha);
    std::vector<std::string> actual;
    for (const auto &e : fs::directory_iterator(game)) {
        auto ext = e.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(),
                       [](unsigned char c) { return (char)std::tolower(c); });
        if (ext == ".big")
            actual.push_back(e.path().filename().string());
    }
    std::sort(actual.begin(), actual.end());
    std::vector<std::string> expected;
    for (auto x : root_archives)
        expected.push_back(x);
    std::sort(expected.begin(), expected.end());
    require(actual == expected, "Unsupported root BIG inventory");
    std::map<std::string, std::vector<Version>> versions;
    for (const auto &d : donors)
        versions[d.resource];
    for (const auto &name : actual)
        archive(game / fs::u8path(name), versions);
    for (const auto &d : donors) {
        std::vector<Version> want;
        for (const auto &v : donor_versions)
            if (d.resource == std::string(v.resource))
                want.push_back({v.archive, v.bytes, v.sha});
        require(versions[d.resource] == want,
                "Original donor versions mismatch: " + std::string(d.resource));
    }
}
static void usage() {
    std::cout << "BFME Hero Mode 7c2 | Windows | BFME 1.03\n"
                 "HeroMode-Check.exe --validate <game-folder>\n"
                 "Check local game files and the Hero Mode module.\n"
                 "Проверка файлов игры и модуля Hero Mode.\n";
}
int wmain(int argc, wchar_t **argv) {
    SetConsoleOutputCP(CP_UTF8);
    if (argc == 1 || (argc == 2 && std::wstring(argv[1]) == L"--help")) {
        usage();
        return 0;
    }
    if (argc != 3 || std::wstring(argv[1]) != L"--validate") {
        usage();
        return 2;
    }
    try {
        validate(fs::absolute(argv[2]));
        std::cout << "PROFILE_AND_ORIGINAL_DONORS_VALIDATED\n"
                     "BFME 1.03 and Hero Mode 7c2 files match the expected profile.\n"
                     "Файлы BFME 1.03 и Hero Mode 7c2 прошли проверку.\n";
        return 0;
    } catch (const std::exception &e) {
        std::cerr << "Check failed / Ошибка проверки: " << e.what() << "\n";
        return 3;
    }
}
