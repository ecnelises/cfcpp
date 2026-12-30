/* cf-test
purpose = "Include a potentially throwing conversion in a noexcept expression."
clauses = ["over.built", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct C {
  operator int *() const;
};
static_assert(!noexcept(*C{}));
int main() { return 42; }
