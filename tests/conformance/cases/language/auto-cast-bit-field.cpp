/* cf-test
purpose = "Read a bit-field without binding a reference to it."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
struct C {
  unsigned f : 7;
};
int main() {
  C c{42};
  return auto(c.f);
}
