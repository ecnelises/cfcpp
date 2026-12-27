/* cf-test
purpose = "Reflect the common primary template through two injected base names in a template-id."
clauses = ["expr.reflect", "temp.local", "class.member.lookup"]
mode = "run"
years = [26]
result = 42
*/
template <class T> struct Base { T value; };
struct Both : Base<int>, Base<long> {};
constexpr auto selected = ^^Both::Base<char>;
static_assert(selected == ^^Base<char>);
int main() {
  typename [:selected:] obj{42};
  return obj.value;
}
