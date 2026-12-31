/* cf-test
purpose = "Follow a chain of namespace directives to a class template."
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
namespace Other {
using namespace N;
}
using namespace Other;
template<class T> struct Value<T *> {
  static constexpr int n = 42;
};
int main() { return N::get<int *>() + N::Value<int *>::n - 42; }
