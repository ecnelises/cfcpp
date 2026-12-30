/* cf-test
purpose = "Use a floating-point conversion for unary minus."
clauses = ["over.built"]
mode = "run"
result = 42
*/
struct C {
  operator double() const { return -42.0; }
};
int main() { return int(-C{}); }
