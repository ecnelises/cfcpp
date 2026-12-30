/* cf-test
purpose = "A better member negation can win over a deleted bool conversion."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct X {
  explicit operator bool() const = delete;
  int operator!() const { return 42; }
};
int main() { return !X{}; }
