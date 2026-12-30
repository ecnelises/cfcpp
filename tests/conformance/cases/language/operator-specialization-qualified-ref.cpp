/* cf-test
purpose = "Distinguish const and mutable lvalue overloads of dereference."
clauses = ["temp.expl.spec", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int operator*() & { return 0; }
  int operator*() const & { return 0; }
};
template<> int A<int>::operator*() const & { return 42; }
int main() {
  A<int> x;
  const auto &y = x;
  return *x + *y;
}
