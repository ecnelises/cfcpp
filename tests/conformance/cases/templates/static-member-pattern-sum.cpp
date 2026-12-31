/* cf-test
purpose = "Compute the value using the type deduced for the inner head."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
template<class X> struct A {
  template<class U> static constexpr int v = 0;
};
template<class X> template<class U> constexpr int A<X>::v<U *> = sizeof(U) + 38;
int main() { return A<int>::v<int *>; }
