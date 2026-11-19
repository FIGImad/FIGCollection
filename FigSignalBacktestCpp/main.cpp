#include <windows.h>
#include <hostfxr.h>
#include <nethost.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

int native_command(int argc, wchar_t** argv);
namespace fs = std::filesystem;

static bool is_managed(const fs::path& path)
{
    std::ifstream file(path, std::ios::binary);
    auto read = [&](auto& value) {
        if (!file.read(reinterpret_cast<char*>(&value), sizeof(value)))
            throw std::runtime_error("Missing or invalid collection DLL: " + path.string());
    };
    IMAGE_DOS_HEADER dos{};
    read(dos);
    if (dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew < sizeof(dos))
        throw std::runtime_error("Invalid collection DLL header");
    file.seekg(dos.e_lfanew);
    DWORD signature{};
    IMAGE_FILE_HEADER coff{};
    read(signature);
    read(coff);
    if (signature != IMAGE_NT_SIGNATURE) throw std::runtime_error("Invalid PE signature");
    const auto start = file.tellg();
    WORD magic{};
    read(magic);
    file.seekg(start);
    auto managed = [&](auto header) {
        if (coff.SizeOfOptionalHeader < sizeof(header)) throw std::runtime_error("Truncated optional header");
        read(header);
        return header.NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR &&
               header.DataDirectory[IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR].VirtualAddress != 0;
    };
    if (magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC) return managed(IMAGE_OPTIONAL_HEADER32{});
    if (magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC) return managed(IMAGE_OPTIONAL_HEADER64{});
    throw std::runtime_error("Unknown PE optional header");
}

int wmain(int argc, wchar_t** argv)
{
    try {
        wchar_t exe[32768];
        const auto length = GetModuleFileNameW(nullptr, exe, ARRAYSIZE(exe));
        if (!length || length == ARRAYSIZE(exe)) throw std::runtime_error("Cannot locate executable");
        auto dir = fs::path(exe).parent_path();
        fs::path plugin;
        bool collection = false;
        for (int i = 2; i < argc; ++i) {
            std::wstring_view option(argv[i]);
            if (option == L"--fixed-output-dir") continue;
            if (++i == argc) throw std::invalid_argument("Missing option value");
            if (option == L"--collection-dll") plugin = argv[i];
            if (option == L"--collection") collection = true;
        }
        std::wstring_view command = argc > 1 ? argv[1] : L"--help";
        if (command == L"--help" || argc == 1) {
            std::cout << "FIGSignalBacktest --list-collections | --test-collection | --calculate-studies | --backtest-batch | --self-test\n"
                         "Select a C++ or C# collection with --collection-dll PATH. Default: managed LADX.\n"
                         "Input: --prices-csv FILE or --dataset ID with database connection options.\n";
            return 0;
        }
        if (command == L"--self-test" || (command == L"--calculate-studies" && !collection && plugin.empty()))
            return native_command(argc, argv);
        if (plugin.empty()) plugin = dir / L"Plugins/LADX/FIG.StudyCollections.LADX.dll";
        if (!is_managed(plugin)) return native_command(argc, argv);

        auto hosting = LoadLibraryExW((dir / L"nethost.dll").c_str(), nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
        auto locate = hosting ? reinterpret_cast<decltype(&get_hostfxr_path)>(GetProcAddress(hosting, "get_hostfxr_path")) : nullptr;
        wchar_t fxr[32768];
        size_t size = ARRAYSIZE(fxr);
        if (!locate || locate(fxr, &size, nullptr)) throw std::runtime_error("Cannot locate the x64 .NET host for the managed plugin");
        auto module = LoadLibraryExW(fxr, nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
        auto start = module ? reinterpret_cast<hostfxr_main_startupinfo_fn>(GetProcAddress(module,"hostfxr_main_startupinfo")) : nullptr;
        if (!start) throw std::runtime_error("Cannot load hostfxr");
        auto root = fs::path(fxr).parent_path().parent_path().parent_path().parent_path();
        std::vector<const wchar_t*> args(argv, argv + argc);
        return start(argc, args.data(), exe, root.c_str(), (dir / L"FigBacktest.Engine.dll").c_str());
    } catch (const std::exception& error) {
        std::cerr << "FIGSignalBacktest fatal: " << error.what() << '\n';
        return 1;
    }
}
