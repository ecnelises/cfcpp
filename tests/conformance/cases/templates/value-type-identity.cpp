/* cf-test
purpose = "Function decay and explicit address-of produce the same template type"
clauses = ["temp.param","temp.arg.nontype","temp.type"]
mode = "run"
result = 42
*/
#include <type_traits>
int first(int n) { return n; }
int second(int n) { return n; }
template <auto f> struct Tag {};
static_assert(std::is_same_v<Tag<first>, Tag<&first>>);
static_assert(!std::is_same_v<Tag<first>, Tag<second>>);
int main() { return 42; }
