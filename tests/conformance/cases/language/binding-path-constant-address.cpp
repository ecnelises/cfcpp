/* cf-test
purpose = "Bind a constexpr reference to a selected member and read it at runtime."
clauses = ["dcl.constinit", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct A {
  int x, y;
};
constexpr const int &r = true ? A{42, 7}.x : A{1, 3}.y;
int main() { return r; }
