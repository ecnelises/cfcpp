/* cf-test
purpose = "A defaulted copy constructor can refer to a later condition."
clauses = ["module.import", "except.spec"]
units = ["units/semantic_class_scope_later_copy.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_later_copy;
int main() {
  X<int> i;
  X<char> c;
  return noexcept(X<int>(i)) && !noexcept(X<char>(c)) ? 42 : 1;
}
