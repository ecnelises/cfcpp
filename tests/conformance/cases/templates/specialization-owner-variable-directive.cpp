/* cf-test
purpose = "Select a variable pattern imported through a using-directive."
clauses = ["temp.spec", "namespace.udir"]
mode = "run"
result = 42
*/
namespace N {
template<class T> inline constexpr int Value = 0;
template<class T> constexpr int get() { return Value<T>; }
} // namespace N
using namespace N;
template<class T> inline constexpr int Value<T *> = 42;
int main() { return N::get<int *>() + N::Value<int *> - 42; }
