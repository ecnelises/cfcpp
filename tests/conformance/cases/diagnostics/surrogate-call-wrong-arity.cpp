/* cf-test
purpose = "The arguments must match the converted function type."
clauses = ["over.call.object"]
mode = "diagnose"
code = "E.overload.none"
*/
using Fn = int (*)(int);
struct Task { operator Fn() const; };
int main() {
  return Task{}(); // cf-fail
}
