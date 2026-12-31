/* cf-test
purpose = "Find a class template through a using-directive."
clauses = ["temp.spec", "namespace.udir"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct Value {
  static constexpr int n = 0;
};
template<class T> constexpr int get() { return Value<T>::n; }
} // namespace N
using namespace N;
template<class T> struct Value<T *> {
  static constexpr int n = 42;
};
int main() { return N::get<int *>() + N::Value<int *>::n - 42; }
