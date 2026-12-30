/* cf-test
purpose = "Refer to a block enumerator inside a lambda without capturing it."
clauses = ["stmt.label", "expr.prim.lambda"]
mode = "run"
result = 42
*/
int main() {
  enum : int { A = 42 };
  auto f = []() {
    enum : int { B = A };
    return B;
  };
  return f();
}
