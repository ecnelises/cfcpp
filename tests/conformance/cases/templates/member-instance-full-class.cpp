/* cf-test
purpose = "A fully specialized enclosing class owns ordinary member templates whose specializations require just one specialization head."
clauses = ["temp.expl.spec", "temp.mem", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> struct S {};
template<> struct S<int> {
  template<class U> int f(U) { return 1; }
};
template<> int S<int>::f<int>(int n) { return n; }
int main() {
  S<int> s;
  return s.f(41) + s.f(1L);
}
