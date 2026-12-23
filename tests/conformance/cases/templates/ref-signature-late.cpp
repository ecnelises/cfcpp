/* cf-test
purpose = "A non-deduced expression can use a value deduced from a later argument"
clauses = ["temp.spec.partial.match","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec.match","temp.deduct.type"]
*/
template <int A, int B> struct X {
  static constexpr int n = 1;
};
template <int V> struct X<V + 1, V> {
  static constexpr int n = 42;
};
static_assert(X<8, 8>::n == 1);
int main() { return X<8, 7>::n; }
