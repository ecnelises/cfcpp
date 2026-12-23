/* cf-test
purpose = "A decltype pattern is checked after deduction and rejects an unrelated argument"
clauses = ["temp.spec.partial.match","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec.match","temp.deduct.type"]
*/
template <class T, class U> struct X {
  static constexpr int n = 1;
};
template <class T> struct X<T, decltype(T{})> {
  static constexpr int n = 42;
};
static_assert(X<int, long>::n == 1);
int main() { return X<int, int>::n; }
