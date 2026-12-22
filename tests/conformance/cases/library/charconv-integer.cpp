/* cf-test
purpose = "Signed conversion handles the two's-complement minimum without negating it in a signed type."
clauses = ["charconv.to.chars","charconv.from.chars"]
mode = "run"
result = 0
*/
#include <charconv>
#include <climits>
int main() {
    char data[66];
    data[65] = '!';
    auto w = std::to_chars(data, data + 65, LLONG_MIN, 2);
    if (w.ec != std::errc{} || w.ptr != data + 65 || data[0] != '-' || data[65] != '!') return 1;
    long long v = 0;
    auto r = std::from_chars(data, w.ptr, v, 2);
    return r.ec == std::errc{} && r.ptr == w.ptr && v == LLONG_MIN ? 0 : 2;
}
