/* cf-test
purpose = "Combine a directive and a using-declaration for class templates."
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
namespace M {
using N::Value;
}
using namespace M;
template<class T> struct Value<T *> {
  static constexpr int n = 42;
};
int main() { return N::get<int *>() + N::Value<int *>::n - 42; }
