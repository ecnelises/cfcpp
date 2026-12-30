/* cf-test
purpose = "Ignore an unrelated non-member operator when the built-in is viable."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct U {};
int operator-(U) { return 0; }
struct C {
  operator int() const { return -42; }
};
int main() { return -C{}; }
