/* cf-test
purpose = "Moving characters within one array works for either direction of overlap."
clauses = ["char.traits.require","char.traits.specializations.char"]
mode = "constexpr"
*/
#include <string_view>
constexpr bool check() {
  char s[]="abcd";
  auto ret=std::char_traits<char>::move(s+1,s,3);
  if (ret!=s+1 || std::string_view(s)!="aabc") return false;
  std::char_traits<char>::move(s,s+1,3);
  return std::string_view(s)=="abcc";
}
static_assert(check());
