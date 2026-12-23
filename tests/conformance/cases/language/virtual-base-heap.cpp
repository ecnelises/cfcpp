/* cf-test
purpose = "Dynamically allocated diamonds preserve virtual base identity."
clauses = ["class.mi","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
struct V {
  int n = 42;
};
struct B : virtual V {};
struct D : B {};
int main() {
  D *p = new D;
  B *b = p;
  int n = b->n;
  delete p;
  return n;
}
