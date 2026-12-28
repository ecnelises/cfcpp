/* cf-test
purpose = "Copy and move construction and assignment must preserve virtual base identity in both source and destination."
clauses = ["class.mi", "class.copy.ctor", "class.copy.assign"]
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
int main() {
  Outer source{};
  source.value = 30;
  source.prefix = 5;
  source.extra = 7;
  Outer copy = source;
  Outer moved = static_cast<Outer &&>(copy);
  Outer assigned{};
  assigned = moved;
  static_cast<Arm &>(moved).value = 1;
  if (source.value != 30 || assigned.value != 30)
    return 1;
  Outer target{};
  target = static_cast<Outer &&>(assigned);
  static_cast<Side &>(assigned).value = 3;
  return static_cast<Side &>(target).value + target.prefix + target.extra;
}
