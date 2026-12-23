/* cf-test
purpose = "Satisfy a type constraint on a deduced lvalue object"
clauses = ["dcl.fct","temp.constr.decl"]
mode = "run"
result = 42
years = [23,26]
*/
template <class T>
concept HasX = requires(T t) { t.x; };
struct S {
  int x;
  int get(this HasX auto &s) { return s.x; }
};
int main() {
  S a{42};
  return a.get();
}
