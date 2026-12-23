/* cf-test
purpose = "Delegating a base constructor does not repeat virtual base initialization."
clauses = ["class.mi","class.base.init"]
mode = "run"
result = 42
*/
int calls = 0;
struct V {
  int n;
  V(int x) : n(x) { ++calls; }
};
struct B : virtual V {
  B() : B(3) {}
  B(int x) : V(x) {}
};
struct D : B {
  D() : V(42), B() {}
};
int main() {
  D d;
  return calls == 1 ? d.n : 0;
}
