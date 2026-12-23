/* cf-test
purpose = "An unscoped enum with explicit underlying type admits a non-narrowing runtime value."
clauses = ["dcl.enum","dcl.init.list"]
mode = "run"
result = 42
*/
enum Unit : unsigned short {};
int main() {
  unsigned char n = 42;
  Unit u{n};
  return u;
}
