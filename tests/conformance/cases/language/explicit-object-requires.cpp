/* cf-test
purpose = "Expose the deduced object to a trailing requires-expression"
clauses = ["dcl.fct","temp.constr.decl"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int get(this auto &s)
    requires requires { s.x; }
  {
    return s.x;
  }
};
int main() {
  S a{42};
  return a.get();
}
