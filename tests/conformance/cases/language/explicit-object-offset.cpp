/* cf-test
purpose = "An explicit object reference can bind to a non-leading base subobject on a member call."
clauses = ["dcl.fct", "dcl.init.ref", "class.mi"]
mode = "run"
result = 42
years = [23, 26]
*/
struct A { int pad; };
struct B {
  int x;
  int get(this const B &s) { return s.x; }
};
struct C : A, B {};
int main() {
  C c{{2}, {42}};
  return c.get();
}
