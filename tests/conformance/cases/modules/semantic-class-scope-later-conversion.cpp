/* cf-test
purpose = "A conversion operator can name a later qualified member in its exception specification."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_conversion.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_conversion;
int main() {
  return noexcept(static_cast<int>(X<int>{})) &&
                 !noexcept(static_cast<int>(X<char>{}))
             ? 42
             : 1;
}
