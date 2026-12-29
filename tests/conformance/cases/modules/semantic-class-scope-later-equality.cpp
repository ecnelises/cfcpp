/* cf-test
purpose = "A defaulted equality operator sees a later constant through a global qualifier."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_equality.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_equality;
int main() {
  X<int> i;
  X<char> c;
  return noexcept(i == i) && !noexcept(c == c) ? 42 : 1;
}
