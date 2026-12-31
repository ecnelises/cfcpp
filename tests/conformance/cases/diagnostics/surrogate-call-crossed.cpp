/* cf-test
purpose = "Reject a tradeoff between the implicit object and an explicit argument."
clauses = ["over.call.object", "over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
using Fn = int (*)(int);
struct Task {
  operator Fn() const;
  int operator()(double) const;
};
int main() {
  return Task{}(40); // cf-fail
}
