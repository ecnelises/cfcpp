/* cf-test
purpose = "Preserve namespace using-declarations during function template instantiation."
clauses = ["namespace.udecl", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace source {
inline constexpr int value = 40;
}
using source::value;
template <class T> constexpr auto add(T x) { return x + value; }
static_assert(add(2) == 42);
int main() { return add(2); }
