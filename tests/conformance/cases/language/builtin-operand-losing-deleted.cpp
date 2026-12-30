/* cf-test
purpose = "Ignore a deleted conversion when a better member operator wins."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct X {
  operator int() const = delete;
  int operator+() const { return 42; }
};
int main() { return +X{}; }
