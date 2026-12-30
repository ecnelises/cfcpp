/* cf-test
purpose = "Instantiate a class member initializer using the pack length."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class... T> struct A {
  int n = 40 + sizeof...(T);
};
template<class... U> constexpr A<U...> x;
int main() { return x<int, int>.n; }
