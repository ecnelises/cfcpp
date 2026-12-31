/* cf-test
purpose = "Rank different function pointer conversions using the explicit arguments."
clauses = ["over.call.object", "over.match.best"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
using Alt = int (*)(double);
int alt(double) { return 17; }
struct Task {
  operator Fn() const { return add; }
  operator Alt() const { return alt; }
};
int main() {
  Task t;
  return t(23) + t(1.0);
}
