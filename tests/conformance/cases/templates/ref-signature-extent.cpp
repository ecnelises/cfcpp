/* cf-test
purpose = "The template argument check validates a dependent sizeof after deduction"
clauses = ["temp.spec.partial.match","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec.match","temp.deduct.type"]
*/
template <class T, int N> struct X {
  static constexpr int n = 1;
};
template <class T> struct X<T, sizeof(T)> {
  static constexpr int n = 42;
};
static_assert(X<int, 2>::n == 1);
int main() { return X<int, 4>::n; }
