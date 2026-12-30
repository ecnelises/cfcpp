/* cf-test
purpose = "Use the specialized function for an object constructed before specialization."
clauses = ["temp.expl.spec", "class.virtual"]
mode = "run"
result = 42
*/
template<class T> struct S {
  virtual int f() { return 1; }
};
S<int> obj;
template<> int S<int>::f() { return 42; }
int main() {
  S<int> s;
  return s.f();
}
