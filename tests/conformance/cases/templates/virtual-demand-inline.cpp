/* cf-test
purpose = "Keep an inline virtual member eligible for an explicit specialization."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 1; }
};
static_assert(sizeof(S<int>) > 0);
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
