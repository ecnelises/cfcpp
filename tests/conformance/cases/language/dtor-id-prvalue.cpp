/* cf-test
purpose = "Check the destructor of a class prvalue in an unevaluated operand."
clauses = ["expr.prim.id.dtor", "expr.unary.noexcept", "expr.ref"]
mode = "run"
result = 42
*/
struct S {
  ~S() {}
};
static_assert(noexcept(S().~S()));
int main() { return 42; }
