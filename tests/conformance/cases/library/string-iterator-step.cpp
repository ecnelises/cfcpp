/* cf-test
purpose = "Preincrement, postdecrement and offset operations preserve independent copies."
clauses = ["string.iterators", "iterator.concept.random.access"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "abc";
  auto i = s.begin();
  auto a = i++;
  auto b = i--;
  ++a;
  a += 1;
  a -= 1;
  return *a == 'b' && *b == 'b' && *i == 'a' && *(2 + i) == 'c' ? 42 : 1;
}
