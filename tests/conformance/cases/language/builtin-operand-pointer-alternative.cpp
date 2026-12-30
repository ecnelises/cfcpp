/* cf-test
purpose = "Unary minus can use an integer conversion when a pointer conversion is also present."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct C {
  operator int *() const { return nullptr; }
  operator int() const { return -42; }
};
int main() { return -C{}; }
