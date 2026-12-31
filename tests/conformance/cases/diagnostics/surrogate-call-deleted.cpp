/* cf-test
purpose = "Reject a selected deleted conversion even when another signature is viable."
clauses = ["over.call.object", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
using Fn = int (*)(int);
using Alt = int (*)(double);
struct Task {
  operator Fn() const = delete;
  operator Alt() const;
};
int main() {
  return Task{}(40); // cf-fail
}
