/* cf-test
purpose = "Use an inherited explicit conversion template in a cast."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct"]
mode = "run"
result = 42
*/
struct Base {
  template <class T> explicit operator T() const { return 42; }
};
struct D : Base {};
int main() { return static_cast<int>(D{}); }
