/* cf-test
purpose = "Select a noninitial member using a constant function as the constinit selector."
clauses = ["dcl.constinit"]
mode = "run"
result = 42
*/
struct A {
  int x, y;
};
constexpr bool choose() { return false; }
constinit const int &r = choose() ? A{7, 9}.x : A{1, 42}.y;
int main() { return r; }
