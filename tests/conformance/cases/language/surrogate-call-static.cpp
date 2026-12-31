/* cf-test
purpose = "The object conversion for a static call operator beats a user-defined conversion."
clauses = ["over.call.object", "over.ics.scs"]
years = [23, 26]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
struct Task {
  operator Fn() const { return add; }
  static int operator()(int) { return 42; }
};
int main() { return Task{}(1); }
