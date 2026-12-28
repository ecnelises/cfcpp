/* cf-test
purpose = "Reach a shared root through either virtual arm in a constant expression without leaving the array element."
clauses = ["class.mi", "expr.const", "dcl.constexpr"]
years = [26]
mode = "run"
result = 42
*/
struct Root {
  int value;
};
struct Prefix {
  int prefix;
};
struct Arm : Prefix, virtual Root {
  int payload;
};
struct Side : virtual Root {
  int extra;
};
struct Outer : virtual Arm, virtual Side {
  int last;
};
constexpr int probe() {
  Outer values[2]{};
  Arm *a = &values[1];
  Side *b = &values[1];
  b->value = 33;
  a->payload = 9;
  if (static_cast<Root *>(a) != static_cast<Root *>(b) || values[0].value)
    return 1;
  return a->value + values[1].payload;
}
static_assert(probe() == 42);
int main() { return probe(); }
