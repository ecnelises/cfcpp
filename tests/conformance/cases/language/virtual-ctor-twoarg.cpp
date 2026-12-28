/* cf-test
purpose = "Preserve a default argument of a user copy constructor when copying a base."
clauses = ["class.mi", "class.base.init", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Root {
  int n;
};
struct Arm : virtual Root {
  int x;
  Arm(int v) : Root{v}, x(n) {}
  Arm(const Arm &s, int delta = 3) : Root{s.n + delta}, x(n + s.n) {}
};
struct Top : Arm {
  Top() : Root{11}, Arm(1) {}
};
int main() {
  Arm a(7);
  Arm b = a;
  Top t;
  Top u = t;
  return b.x + u.x + 3;
}
