/* cf-test
purpose = "Calling a reference to a function pointer reads the current pointer."
clauses = ["over.call.object", "dcl.ref"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
struct Task {
  Fn fn;
  operator Fn &() { return fn; }
};
int main() {
  Task t{add};
  return t(40);
}
