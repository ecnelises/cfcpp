/* cf-test
purpose = "Use a variable template from a dependent qualified argument."
clauses = ["temp.arg.template", "temp.names"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  template <class> static constexpr int get = 42;
};
template <template <class> auto V> int apply() { return V<char>; }
template <class T> int f() { return apply<T::template get>(); }
int main() { return f<X>(); }
