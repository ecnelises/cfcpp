/* cf-test
purpose = "A reference returned by a subscript overload does not extend its receiver."
clauses = ["class.temporary", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct A {
  int a[2];
  constexpr int &&operator[](int k) && { return static_cast<int &&>(a[k]); }
};
constexpr const int &v = A{{1, 42}}[1]; // cf-fail
int main() { return 42; }
