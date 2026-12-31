/* cf-test
purpose = "An lvalue-qualified conversion is unavailable on a temporary."
clauses = ["over.call.object"]
mode = "diagnose"
code = "E.lookup.member"
*/
using Fn = int (*)(int);
struct Task { operator Fn() &; };
int main() {
  return Task{}(40); // cf-fail
}
