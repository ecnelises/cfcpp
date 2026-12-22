/* cf-test
purpose = "A rotation reduces signed shift counts modulo the number of value bits."
clauses = ["bit.rotate"]
mode = "run"
result = 0
*/
#include <bit>
#include <climits>
int main() {
    for (unsigned i = 0; i < 256; ++i) {
        auto byte = static_cast<unsigned char>(i);
        if (std::rotl(byte, -9) != ((i >> 1) | ((i & 1u) << 7))) return 1;
        if (std::rotr(byte, INT_MIN) != byte) return 2;
    }
    return std::rotr(1ull, 1) == (1ull << 63) ? 0 : 3;
}
