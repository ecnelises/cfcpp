/* cf-test
purpose = "Inherit an explicit conversion in a Boolean context"
clauses = ["class.conv.fct"]
mode = "run"
result = 42
*/
struct B {
  int x;
  explicit operator bool() const { return x == 42; }
};
struct D : B {};
int main() {
  D d{{42}};
  return d ? 42 : 1;
}
