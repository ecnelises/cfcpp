/* cf-test
purpose = "Use the implicit object for a later unevaluated data member access."
clauses = ["module.import", "except.spec", "expr.prim.this"]
units = ["units/semantic_class_scope_later_this.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_this;
int main() {
  return noexcept(X<int>{}.f()) && !noexcept(X<char>{}.f()) ? 42 : 1;
}
