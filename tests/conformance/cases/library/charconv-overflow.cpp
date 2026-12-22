/* cf-test
purpose = "Overflow consumes the entire matching digit sequence and leaves the destination unchanged."
clauses = ["charconv.from.chars"]
mode = "run"
result = 0
*/
#include <charconv>
int main() {
    const char input[] = "9999999999999999999999999x";
    signed char n = 42;
    auto r = std::from_chars(input, input + 26, n);
    return r.ec == std::errc::result_out_of_range && r.ptr == input + 25 && n == 42 ? 0 : 1;
}
