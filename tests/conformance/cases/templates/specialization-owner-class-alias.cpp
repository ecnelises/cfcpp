/* cf-test
purpose = "Qualify the class primary with a namespace alias."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct Value {
  static constexpr int n = 0;
};
template<class T> constexpr int get() { return Value<T>::n; }
} // namespace N
namespace Alias = N;
template<class T> struct Alias::Value<T *> {
  static constexpr int n = 42;
};
int main() { return N::get<int *>() + N::Value<int *>::n - 42; }
