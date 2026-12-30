/* cf-test
purpose = "Use block-scope enumerators to initialize and index a static array."
clauses = ["stmt.label", "dcl.enum"]
mode = "run"
result = 42
*/
int main() {
  using T = unsigned char;
  enum : T { A, B = 2, C = 40 };
  static constexpr T m[] = {B, C};
  return m[A] + m[1];
}
