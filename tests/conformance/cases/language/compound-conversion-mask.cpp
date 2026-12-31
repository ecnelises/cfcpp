/* cf-test
purpose = "Update an unsigned byte through a wrapper conversion and an unscoped mask."
clauses = ["over.built", "over.match.oper", "class.conv.fct"]
mode = "run"
result = 42
*/
struct Arm {
  unsigned char f = 40;
  enum Flag { Mask = 2 };
  operator unsigned char &() { return f; }
};
int main() {
  Arm a;
  a |= Arm::Mask;
  return a.f;
}
