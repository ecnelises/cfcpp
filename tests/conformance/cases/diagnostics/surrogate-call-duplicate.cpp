/* cf-test
purpose = "Distinct conversions may supply identical surrogate signatures."
clauses = ["over.call.object", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
using Fn = int (*)(int);
struct Task {
  operator Fn();
  operator Fn() const;
};
Task t;
int main() {
  return t(40); // cf-fail
}
