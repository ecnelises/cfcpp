/* cf-test
purpose = "A default constructor defaulted outside the class evaluates a default member initializer."
clauses = ["dcl.fct.def.default", "class.base.init"]
mode = "run"
result = 42
*/
struct State { bool active = false; int n = 42; State(); };
State::State() = default;
int main() { State s; return s.active ? 1 : s.n; }
