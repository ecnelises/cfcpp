/* cf-test
purpose = "Count an enclosing template parameter pack in a static initializer."
clauses = ["temp.static","temp.variadic"]
mode = "run"
result = 42
*/
template <class... T> struct S {
  static int n;
};
template <class... A> int S<A...>::n = 40 + sizeof...(A);
int main() { return S<int, float>::n; }
