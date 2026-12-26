/* cf-test
purpose = "Deduce placeholders with independent declarators and preserve references across module imports."
clauses = ["module.interface", "dcl.spec.auto", "class.static.data", "temp.inst"]
mode = "run"
result = 42
units = ["units/semantic_template_placeholders.cppm"]
*/
import semantic_template_placeholders;
inline constexpr int answer = 42;
using ValuesOf = Pointers<&answer>;
static_assert(ValuesOf::first == &answer && ValuesOf::last == &answer);
static_assert(ValuesOf::again == ValuesOf::copy && ValuesOf::copy == &answer);
static_assert(&ValuesOf::ref == &answer && &ValuesOf::bound == &answer);
static_assert(&ValuesOf::alias == &answer);
static_assert(ValuesOf::address == &ValuesOf::value);
static_assert(ValuesOf::read() == Values<21>::twice);
static_assert(ValuesOf{}.get() == ValuesOf::value);
static_assert(ptr<&answer> == &answer);
static_assert(&element<&answer> == &answer && &reference<&answer> == &answer);
int main() {
  ValuesOf object{};
  return object.get() + ValuesOf::read() - *ptr<&answer>;
}
