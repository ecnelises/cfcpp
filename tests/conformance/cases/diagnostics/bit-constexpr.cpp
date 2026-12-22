/* cf-test
purpose = "A pointer subobject prevents constant evaluation of bit_cast."
clauses = ["bit.cast","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <bit>
struct Handle { const int* ptr; };
constexpr int n = 1;
constexpr Handle h{&n};
constexpr auto p = std::bit_cast<const int*>(h); // cf-fail
