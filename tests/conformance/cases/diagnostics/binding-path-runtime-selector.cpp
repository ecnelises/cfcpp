/* cf-test
purpose = "Reject a nonconstant selector in a constinit reference."
clauses = ["dcl.constinit"]
mode = "diagnose"
code = "E.constexpr"
*/
struct A {
  int x, y;
};
bool choose() { return false; }
constinit const int &r = choose() ? A{7, 9}.x : A{1, 42}.y; // cf-fail
int main() { return r; }
