/* cf-test
purpose = "Explicitly naming the call operator excludes pointer conversions."
clauses = ["over.call.object"]
mode = "diagnose"
code = "E.overload.none"
*/
using Fn = int (*)(int);
struct Task {
  operator Fn() const;
  int operator()() const;
};
int main() {
  return Task{}.operator()(40); // cf-fail
}
