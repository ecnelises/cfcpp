/* cf-test
purpose = "Check access when the selected conversion is invoked."
clauses = ["over.call.object", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
using Fn = int (*)(int);
class Task { operator Fn() const; };
int main() {
  return Task{}(40); // cf-fail
}
