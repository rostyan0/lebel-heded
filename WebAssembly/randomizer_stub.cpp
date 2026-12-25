#include <cstddef>

extern "C" int randomize_rom(const unsigned char *rom, std::size_t rom_size) {
    (void)rom;
    (void)rom_size;
    return -1;
}
