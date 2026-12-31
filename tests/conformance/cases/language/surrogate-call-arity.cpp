/* cf-test
purpose = "Include the pointer conversion when the member has different arity."
clauses = ["over.call.object", "over.match.viable"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
struct Task {
  operator Fn() const { return add; }
  int operator()() const { return 0; }
};
int main() { return Task{}(40); }
