/* cf-test
purpose = "Reject a past-the-end derived pointer as the source of a constant base pointer."
clauses = ["expr.const", "conv.ptr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct E {};
struct D : E {
  int x;
};
constexpr D a[1] = {};
constexpr const E *e = static_cast<const E *>(a + 1); // cf-fail
int main() { return 0; }
