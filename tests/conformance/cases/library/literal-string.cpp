/* cf-test
purpose = "A string literal suffix produces an owning string including any embedded null characters."
clauses = ["basic.string.literals","namespace.def"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
using namespace std::string_literals;
int main() {
  auto text="ab\0c"s;
  text[0]='z';
  return text.size()==4 && text[0]=='z' && text[2]==0 && text[3]=='c' ? 42 : 1;
}
