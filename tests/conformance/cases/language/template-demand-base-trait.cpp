/* cf-test
purpose = "A base-of query on different classes uses the derived class definition."
clauses = ["temp.inst","meta.rel"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
struct Root {};
template <class T> struct A : Root {};
static_assert(std::is_base_of_v<Root, A<int>>);
int main() { return 42; }
