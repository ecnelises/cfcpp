/* cf-test
purpose = "Preserve defaulted and deleted copy/move assignment operators and destructors on semantic class templates."
clauses = ["class.copy.assign", "class.dtor", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_special.cppm"]
*/
import semantic_template_special;

constexpr int check_assign() {
  Handle<int> a(1);
  Handle<int> b(42);
  a = b;
  return a.get();
}
static_assert(check_assign() == 42);

int main() {
  Handle<int> a(1);
  Handle<int> b(42);
  a = b;
  return a.get();
}
