/* cf-test
purpose = "Require the copy constructor when the spelling occurs only as a qualified type."
clauses = ["expr.prim.lambda.capture", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
*/
namespace lib {
using code = int;
}
struct NoCopy {
  int value = 40;
  NoCopy() = default;
  NoCopy(const NoCopy &) = delete;
};
int main() {
  NoCopy code;
  auto f = [=](lib::code n) { return code.value + n; }; // cf-fail
  return f(2);
}
