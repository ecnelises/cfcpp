/* cf-test
purpose = "Preserve the class primary named in a using-declaration."
clauses = ["temp.spec", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct Value {
  static constexpr int n = 0;
};
template<class T> constexpr int get() { return Value<T>::n; }
} // namespace N
using N::Value;
template<class T> struct Value<T *> {
  static constexpr int n = 42;
};
int main() { return N::get<int *>() + N::Value<int *>::n - 42; }
