/* cf-test
purpose = "An ordinary member and an explicitly identified member template with the same function type retain distinct specializations."
clauses = ["temp.expl.spec", "temp.deduct.decl", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int f(int) { return 1; }
  template<class U> int f(U) { return 2; }
};
template<> int S<int>::f(int n) { return n - 1; }
template<> template<> int S<int>::f<>(int n) { return n + 1; }
int main() {
  S<int> s;
  return s.f(22) + s.f<>(20);
}
