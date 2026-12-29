/* cf-test
purpose = "Update a nonzero-offset base without disturbing its predecessor."
clauses = ["namespace.udecl", "class.mi"]
mode = "run"
result = 42
*/
struct Prefix {
  int first;
};
struct Base {
  int n;
};
struct C : Prefix, Base {
  using Base::operator=;
};
int main() {
  C c{{19}, {10}};
  c = Base{23};
  return c.first + c.n;
}
