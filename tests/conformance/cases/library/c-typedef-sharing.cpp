/* cf-test
purpose = "Mix C and C++ headers in both orders and use identical typedefs in redeclarations"
clauses = ["headers", "cstdint.syn", "cstddef.syn"]
mode = "run"
result = 42
*/
#include <stdint.h>
#include <cstdint>
#include <cstddef>
#include <stddef.h>
int sum(int64_t, size_t);
int sum(std::int64_t x, std::size_t y) { return x + y; }
int main() { return sum(40, 2); }
