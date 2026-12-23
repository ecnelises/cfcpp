/* cf-test
purpose = "A global derived object has valid virtual base links before main."
clauses = ["class.mi","basic.start.dynamic"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
};
struct A : virtual V {};
struct B : virtual V {};
struct D : A, B {};
D d;
int main() { return d.n; }
