/* cf-test
purpose = "Use module-relative class and alias templates as defaults, including through an omitted argument in a nested template-id."
clauses = ["module.interface", "temp.arg.template", "temp.param", "temp.alias", "temp.names"]
mode = "run"
result = 42
units = ["units/semantic_template_binding.cppm"]
*/
import semantic_template_binding;

template<class> struct Slot {};
template<class T> struct Local { T n; };
int main() {
  Wrap<int> first{10};
  Pointer<int> p = &first.value;
  Wrap<int, Local> second{11};
  DefaultTable<int> third{{21}};
  return *p + second.n + third.row.value;
}
