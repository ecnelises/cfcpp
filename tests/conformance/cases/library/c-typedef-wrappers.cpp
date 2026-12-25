/* cf-test
purpose = "The cfcpp C++ header profile supplies both spellings of integer and size typedefs"
clauses = ["headers", "cstddef.syn", "cstdint.syn"]
mode = "run"
result = 42
profile = "global-c-names"
*/
#include <cstddef>
#include <cstdint>
struct View {
  ::uint32_t count;
  constexpr operator size_t() const { return count; }
};
int64_t add(std::int64_t a, std::size_t b) { return a + b; }
int main() { return add(40, View{2}); }
