/* cf-test
purpose = "Filter conversions by the value category of the object."
clauses = ["over.call.object", "over.match.funcs"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
int dec(int x) { return x - 1; }
struct Task {
  operator Fn() & { return add; }
  operator Fn() && { return dec; }
};
int main() {
  Task t;
  return t(39) + Task{}(2);
}
