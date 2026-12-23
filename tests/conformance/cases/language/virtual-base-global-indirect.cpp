/* cf-test
purpose = "A global intermediate subobject holds a link to the shared storage."
clauses = ["class.mi","basic.start.dynamic"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct B : virtual V {
  int y = 1;
};
struct D : B {
  int z = 3;
};
D g;
int main() { return g.n; }
