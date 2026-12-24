/* cf-test
purpose = "Annotations belong to individual class template specializations"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct[[=42]] D {};
constexpr auto a1 = annotations_of(^^D<int>)[0];
constexpr auto a2 = annotations_of(^^D<char>)[0];
static_assert(a1 != a2);
static_assert(constant_of(a1) == constant_of(a2));
int main() { return 42; }
