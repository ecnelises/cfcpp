/* cf-test
purpose = "Adjust a covariant return through an embedded arm with two shared virtual bases and preserve null."
clauses = ["class.mi", "class.virtual", "conv.ptr"]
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
struct Factory {
  virtual Empty *get(bool) = 0;
};
struct Derived : Factory {
  Arm *a;
  Arm *get(bool b) override { return b ? a : nullptr; }
};
Empty *make(Factory &f, bool value) { return f.get(value); }
int main() {
  Reversed d{};
  Derived f;
  f.a = &d;
  if (make(f, false))
    return 1;
  return make(f, true) == static_cast<Empty *>(&d) ? 42 : 2;
}
