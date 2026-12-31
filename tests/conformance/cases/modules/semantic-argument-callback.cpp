/* cf-test
purpose = "Pass a braced argument through a surrogate, member call or ADL in an imported function template."
clauses = ["module.import", "dcl.init.list", "expr.call", "over.call.object", "basic.lookup.argdep"]
units = ["units/semantic_argument_callback.cppm"]
mode = "run"
result = 42
*/
import semantic_argument_callback;
constexpr int add(int n) { return n + 2; }
using Signature = int (*)(int);
struct Action {
  constexpr operator Signature() const { return add; }
};
struct Number { int value; };
struct Worker {
  constexpr int eval(Number n) const { return n.value + 2; }
};
constexpr int evaluate(Worker, Number n) { return n.value + 2; }
static_assert(invoke_list(Action{}, 40) == 42);
static_assert(invoke_member(Worker{}, 40) == 42);
int main() { return invoke_adl(Worker{}, 40); }
