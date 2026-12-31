/* cf-test
purpose = "Prefer a member with an exact object match over an inaccessible pointer conversion."
clauses = ["over.call.object", "over.match.best", "class.access"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
struct Task {
  int operator()(int) const { return 42; }
private:
  operator Fn() const { return add; }
};
int main() { return Task{}(1); }
