/* cf-test
purpose = "Skip a throwing mem-initializer for a virtual base owned by an outer constructor."
clauses = ["class.mi", "class.base.init", "except.ctor"]
mode = "run"
result = 42
*/
int n;
int source(int v) {
  ++n;
  if (v < 0)
    throw v;
  return v;
}
struct Root {
  int x;
};
struct Arm : virtual Root {
  Arm(int v) : Root{source(v)} {}
};
struct Top : Arm {
  int y;
  Top() : Root{42}, Arm(-1), y(x) {}
};
int main() {
  Top t;
  if (n != 0)
    return 1;
  try {
    Arm a(-1);
    return 2;
  } catch (int i) {
    return n == 1 && i == -1 ? t.y : 3;
  }
}
