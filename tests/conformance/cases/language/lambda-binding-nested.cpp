/* cf-test
purpose = "Propagate the capture across both call operators."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
namespace lib {
using code = int;
}
int main() {
  int code = 40;
  auto f = [&](int a) { return [&](lib::code b) { return code + b; }(a); };
  return f(2);
}
