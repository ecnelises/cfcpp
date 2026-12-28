/* cf-test
purpose = "Omit evaluation of a virtual base initializer for a base subobject."
clauses = ["class.mi", "class.base.init"]
mode = "run"
result = 42
*/
int hits;
int bump() {
  ++hits;
  return 9;
}
struct Root {
  int value;
  Root(int v) : value(v) {}
};
struct Arm : virtual Root {
  int x;
  Arm(int a) : Root(bump()), x(value + a) {}
};
struct Top : Arm {
  long long y;
  Top() : Root(25), Arm(4), y(0) {}
};
int main() {
  Top t;
  if (hits)
    return 1;
  Arm a(4);
  if (hits != 1 || t.value != 25)
    return 2;
  return t.x + a.x;
}
