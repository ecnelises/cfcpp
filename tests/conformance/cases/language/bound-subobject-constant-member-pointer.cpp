/* cf-test
purpose = "Form a constant reference to the designated data member."
clauses = ["class.temporary", "expr.const"]
mode = "run"
result = 42
*/
struct A {
  int n;
};
constexpr const int &v = A{42}.*&A::n;
int main() { return v; }
