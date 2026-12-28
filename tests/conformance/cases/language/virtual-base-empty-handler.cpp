/* cf-test
purpose = "A pointer handler and a reference handler select the same empty virtual base as a normal conversion."
clauses = ["class.mi", "except.handle", "conv.ptr"]
mode = "run"
result = 42
*/
struct Empty {};
struct Root {
  int n;
};
struct Arm : virtual Empty, virtual Root {
  int a;
};
// The order of the two shared bases differs in the complete objects.
struct Reversed : virtual Root, Arm {
  int b;
};
struct Split : virtual Empty, virtual Arm {
  int c;
};
int main() {
  Reversed d{};
  Arm *p = &d;
  try {
    throw p;
  } catch (Empty *q) {
    if (q != static_cast<Empty *>(&d))
      return 1;
  }
  try {
    throw d;
  } catch (Empty &ref) {
    return &ref != static_cast<Empty *>(&d) ? 42 : 2;
  }
  return 3;
}
