/* cf-test
purpose = "Exclude explicit conversions from call syntax."
clauses = ["over.call.object"]
mode = "diagnose"
code = "E.lookup.member"
*/
using Fn = int (*)(int);
struct Task { explicit operator Fn() const; };
int main() {
  return Task{}(40); // cf-fail
}
