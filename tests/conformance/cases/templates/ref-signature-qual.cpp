/* cf-test
purpose = "A dependent nested type is substituted after a later type parameter is known"
clauses = ["temp.spec.partial.match","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec.match","temp.deduct.type"]
*/
struct A {
  using type = int;
};
template <class T, class U> struct X {
  static constexpr int n = 1;
};
template <class T> struct X<typename T::type, T> {
  static constexpr int n = 42;
};
static_assert(X<long, A>::n == 1 && X<int, int>::n == 1);
int main() { return X<int, A>::n; }
