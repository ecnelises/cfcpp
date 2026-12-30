/* cf-test
purpose = "Preserve a nonthrowing conversion in an unevaluated operand."
clauses = ["over.built", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct C {
  operator int *() const noexcept;
};
static_assert(noexcept(*C{}));
int main() { return 42; }
