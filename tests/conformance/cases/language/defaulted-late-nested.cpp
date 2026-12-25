/* cf-test
purpose = "A containing constructor calls the user-provided defaulted constructor of its member."
clauses = ["dcl.fct.def.default", "class.base.init"]
mode = "run"
result = 42
*/
struct Guard {
  bool engaged = false;
  Guard();
  ~Guard();
};
Guard::Guard() = default;
Guard::~Guard() = default;
struct Run { Guard guard; Run() {} };
int main() { Run r; return r.guard.engaged ? 1 : 42; }
