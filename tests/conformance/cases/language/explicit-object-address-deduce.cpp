/* cf-test
purpose = "Deduce the object specialization from a function pointer target"
clauses = ["dcl.fct","over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  template <class T> int get(this T &&s) { return s.x; }
};
int main() {
  int (*p)(S &) = &S::get;
  S s{42};
  return p(s);
}
