/* cf-test
purpose = "Pass a named or forwarded class or alias template through a dependent template-id in an imported alias."
clauses = ["module.interface", "temp.arg.template", "temp.alias", "temp.names"]
mode = "run"
result = 42
units = ["units/semantic_template_application.cppm"]
*/
import semantic_template_application;

template<class T> struct Slot { T different; };
template<class T> struct Local { T item; };
int main() {
  Stored<int> first{{20}};
  Address<int> addr = &first.data.value;
  Wrapped<int, Local> second{{10}};
  Forward<int, Slot> last{12};
  return *addr + second.data.item + last.different;
}
