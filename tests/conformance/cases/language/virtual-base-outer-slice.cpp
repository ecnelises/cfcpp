/* cf-test
purpose = "Slicing an intermediate virtual base reconstructs the root in an independent object."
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
  Outer d{};
  d.value = 17;
  d.payload = 5;
  Arm copy = static_cast<Arm &>(d);
  d.value = 3;
  Arm other{};
  other = copy;
  copy.value = 9;
  static_cast<Arm &>(d) = other;
  other.value = 2;
  return d.value + static_cast<Side &>(d).value + other.payload + other.value +
         1;
}
