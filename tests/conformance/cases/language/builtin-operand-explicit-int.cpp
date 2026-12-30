/* cf-test
purpose = "An explicit integer conversion cannot make built-in negation viable."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct D {};
int operator!(D) { return 42; }
struct X {
  operator D() const { return {}; }
  explicit operator int() const { return 0; }
};
int main() { return !X{}; }
