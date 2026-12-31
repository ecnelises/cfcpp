/* cf-test
purpose = "An unselected deleted conversion does not prevent a better call."
clauses = ["over.call.object", "dcl.fct.def.delete"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
using Alt = int (*)(double);
int alt(double) { return 17; }
struct Task {
  operator Fn() const = delete;
  operator Alt() const { return alt; }
};
int main() { return Task{}(0.0) + 25; }
