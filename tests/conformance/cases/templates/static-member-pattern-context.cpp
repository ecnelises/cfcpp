/* cf-test
purpose = "Read an enclosing constant when initializing a selected specialization."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A {
  static constexpr int n = 42;
  template<class U> static constexpr int v = 0;
};
template<class X> template<class U> constexpr int A<X>::v<U *> = n;
int main() { return A<int>::v<int *>; }
