/* cf-test
purpose = "A decimal just above the binary32 midpoint rounds up without a double rounding through binary64."
clauses = ["charconv.from.chars"]
mode = "run"
reference_requires = { __cpp_lib_to_chars = 201611 }
result = 0
*/
#include <charconv>
int main() {
    const char input[] = "1.00000005960464477539062500000000001";
    float f = 0;
    auto end = input + sizeof(input) - 1;
    auto r = std::from_chars(input, end, f);
    return r.ec == std::errc{} && r.ptr == end && f == 0x1.000002p+0f ? 0 : 1;
}
