/* cf-test
purpose = "Preserve the variable primary named in a using-declaration."
clauses = ["temp.spec", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace N {
template<class T> inline constexpr int Value = 0;
template<class T> constexpr int get() { return Value<T>; }
} // namespace N
using N::Value;
template<class T> inline constexpr int Value<T *> = 42;
int main() { return N::get<int *>() + N::Value<int *> - 42; }
