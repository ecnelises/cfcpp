/* cf-test
purpose = "Value-initializing an intermediate subobject preserves its outgoing virtual links."
clauses = ["class.mi","dcl.init"]
mode = "run"
result = 42
*/
struct V {
  int n = 0;
};
struct W : virtual V {};
struct A : W {};
struct D : A {
  D() : A() { n = 42; }
};
int main() {
  D d;
  return d.n;
}
