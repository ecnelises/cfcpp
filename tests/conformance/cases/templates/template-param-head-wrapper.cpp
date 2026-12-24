/* cf-test
purpose = "Pass template parameters through a class specialization."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept Yes = true;
template <class> constexpr int n = 42;
template <template <class> concept C, template <class> auto V> struct A {
  template <C T> int f(T x) { return V<T> + x; }
};
int main() { return A<Yes, n>{}.f(0); }
