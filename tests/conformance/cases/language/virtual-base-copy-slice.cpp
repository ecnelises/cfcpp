/* cf-test
purpose = "Slicing a base reference copies from the shared storage of the complete source."
clauses = ["class.mi","class.copy.ctor"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct B : virtual V {};
struct D : B {
  int pad[17];
};
int main() {
  D d;
  B &b = d;
  B tmp = b;
  b.n = 1;
  return tmp.n;
}
