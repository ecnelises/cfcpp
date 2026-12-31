/* cf-test
purpose = "Use the member template type parameter for a functional cast."
clauses = ["basic.scope.temp"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class get> int f() { return get(42); }
};
int main() { return A<int>{}.f<int>(); }
