/* cf-test
purpose = "Address the inner variant of an anonymous union inside a union."
clauses = ["class.union.anon","expr.mptr.oper"]
mode = "run"
result = 42
*/
union U {
  int n;
  union {
    int x;
    int y;
  };
};
int main() {
  U v;
  v.y = 42;
  int U::*p = &U::y;
  return v.*p;
}
