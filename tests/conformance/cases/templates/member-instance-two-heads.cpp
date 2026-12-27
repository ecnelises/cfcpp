/* cf-test
purpose = "An explicit specialization of a member function template can specialize the enclosing template and member independently."
clauses = ["temp.expl.spec", "temp.deduct.decl", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct S {
  template<class U> int f(U) { return 1; }
};
template<> template<> int S<int>::f<int>(int x) { return x; }
int main() {
  S<int> s;
  return s.f(40) + s.f(9L) + S<long>{}.f(9);
}
