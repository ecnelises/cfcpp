/* cf-test
purpose = "Match a definition in the namespace enclosing the class"
clauses = ["dcl.fct","class.mfct.non.static"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int get(this S &);
};
int S::get(this S &s) { return s.x; }
int main() {
  S s{42};
  return s.get();
}
