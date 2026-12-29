/* cf-test
purpose = "Destruction observes the condition declared later in the specialization."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_destructor.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_destructor;
int main() {
  X<int> i;
  X<char> c;
  return noexcept(i.~X()) && !noexcept(c.~X()) ? 42 : 1;
}
