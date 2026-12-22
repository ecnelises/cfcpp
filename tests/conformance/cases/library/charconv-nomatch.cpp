/* cf-test
purpose = "No leading spaces or plus sign are consumed and minus cannot start an unsigned conversion."
clauses = ["charconv.from.chars"]
mode = "run"
result = 0
*/
#include <charconv>
int main() {
    const char input[] = " +1-2";
    unsigned n = 42;
    for (int i = 0; i < 4; ++i) {
        if (i == 2) continue;
        auto r = std::from_chars(input + i, input + 5, n);
        if (r.ec != std::errc::invalid_argument || r.ptr != input + i || n != 42) return 1;
    }
    return 0;
}
