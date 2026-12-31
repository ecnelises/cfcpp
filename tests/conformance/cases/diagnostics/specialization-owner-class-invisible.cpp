/* cf-test
purpose = "Reject a class primary outside unqualified lookup."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
namespace N {
template<class T> struct Value {
  static constexpr int n = 0;
};
template<class T> constexpr int get() { return Value<T>::n; }
} // namespace N
template<class T> struct Value<T *> { // cf-fail
  static constexpr int n = 42;
};
int main() { return N::get<int *>() + N::Value<int *>::n - 42; }
