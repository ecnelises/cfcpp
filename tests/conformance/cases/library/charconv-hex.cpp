/* cf-test
purpose = "Hexadecimal floating input and output omit the 0x prefix and use a binary exponent."
clauses = ["charconv.from.chars","charconv.to.chars"]
mode = "run"
reference_requires = { __cpp_lib_to_chars = 201611 }
result = 0
*/
#include <charconv>
int main() {
    using F = std::chars_format;
    const char text[] = "0x1.8p+1";
    float f = -1;
    auto a = std::from_chars(text, text + 8, f, F::hex);
    if (a.ptr != text + 1 || f != 0 || a.ec != std::errc{}) return 1;
    auto b = std::from_chars(text + 2, text + 8, f, F::hex);
    if (b.ptr != text + 8 || f != 3 || b.ec != std::errc{}) return 2;
    char data[6];
    auto w = std::to_chars(data, data + 6, f, F::hex);
    if (w.ptr != data + 6 || w.ec != std::errc{}) return 3;
    for (int i = 0; i < 6; ++i) if (data[i] != text[i+2]) return 4;
    return 0;
}
