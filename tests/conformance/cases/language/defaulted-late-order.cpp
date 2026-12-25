/* cf-test
purpose = "Initialize a base and two members in declaration order during late defaulting."
clauses = ["dcl.fct.def.default", "class.base.init"]
mode = "run"
result = 42
*/
int order;
struct Base { Base() { order = 4; } };
struct Step { Step() { order = 10 * order + 2; } };
struct Derived : Base { Step first; int second = order; Derived(); };
Derived::Derived() = default;
int main() { Derived d{}; return d.second; }
