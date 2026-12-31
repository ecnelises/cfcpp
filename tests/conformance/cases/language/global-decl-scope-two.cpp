/* cf-test
purpose = "Keep a multi-token built-in return type."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
long long f();
namespace N {
class B {
  static constexpr int n = 42;
  friend long long ::f();
};
} // namespace N
long long f() { return N::B::n; }
int main() { return f(); }
