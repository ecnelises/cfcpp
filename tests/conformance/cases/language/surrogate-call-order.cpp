/* cf-test
purpose = "Evaluate the object once and invoke its conversion before evaluating arguments."
clauses = ["over.call.object", "expr.call"]
mode = "run"
result = 42
*/
int calls, conversions;
int check(int n) { return calls == 1 && conversions == 1 ? n : 1; }
using Fn = int (*)(int);
struct Task {
  operator Fn() { ++conversions; return check; }
};
Task make() { ++calls; return {}; }
int main() { return make()(conversions + 41); }
