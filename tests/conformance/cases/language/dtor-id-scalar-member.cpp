/* cf-test
purpose = "Look up both scalar names in the class that declares the typedef."
clauses = ["expr.prim.id.dtor", "basic.lookup.qual", "expr.prim.id.qual"]
mode = "run"
result = 42
*/
struct C {
  using A = int;
};
int main() {
  int n = 42;
  int r = n;
  n.C::A::~A();
  return r;
}
