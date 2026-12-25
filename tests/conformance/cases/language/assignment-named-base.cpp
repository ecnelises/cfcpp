/* cf-test
purpose = "Assign through a qualified implicit base operator without changing other subobjects"
clauses = ["class.copy.assign", "expr.call"]
mode = "run"
result = 42
*/
struct First { int x; };
struct Base { int x; };
struct Derived : First, Base {
  int y;
  void set(const Derived &other) { Base::operator=(other); }
};
int main() {
  Derived a{{1}, {2}, 3}, b{{0}, {38}, 0};
  a.set(b);
  return a.First::x + a.Base::x + a.y;
}
