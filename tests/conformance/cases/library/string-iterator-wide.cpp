/* cf-test
purpose = "Modifiers on a UTF-16 string maintain the element type through iterator arithmetic."
clauses = ["string.iterators", "string.insert", "string.erase"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::u16string s = u"abc";
  auto copy = s.insert(0, 2, u'x');
  auto i = s.erase(s.begin(), s.begin() + 2);
  return *i == u'a' && copy == u"xxabc" ? 42 : 1;
}
