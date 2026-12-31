/* cf-test
purpose = "A non-const conversion cannot be called on a const object."
clauses = ["over.call.object"]
mode = "diagnose"
code = "E.lookup.member"
*/
using Fn = int (*)(int);
struct Task { operator Fn(); };
const Task t{};
int main() {
  return t(40); // cf-fail
}
