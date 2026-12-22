/* cf-test
purpose = "C++23 integer character conversions can execute during constant evaluation for bases up to 36."
clauses = ["charconv.to.chars","charconv.from.chars"]
mode = "constexpr"
years = [23,26]
*/
#include <charconv>
constexpr bool conversion() {
    char data[3] = {'_', '_', '!'};
    auto [ptr, ec] = std::to_chars(data, data + 2, 1295, 36);
    if (ptr != data + 2 || ec != std::errc{} || data[0] != 'z' || data[1] != 'z') return false;
    data[1] = 'Z';
    unsigned v = 0;
    auto read = std::from_chars(data, data + 3, v, 36);
    return v == 1295 && read.ptr == ptr && read.ec == std::errc{} && data[2] == '!';
}
static_assert(conversion());
