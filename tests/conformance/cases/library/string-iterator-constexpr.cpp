/* cf-test
purpose = "String positioning, insertion and erasure share one contiguous sequence during constant evaluation."
clauses = ["string.iterators", "string.insert", "string.erase"]
mode = "constexpr"
*/
#include <string>
#include <memory>
static_assert([] {
  std::string s = "abc";
  s.insert(0, 2, 'x');
  s.erase(s.begin());
  return s == "xabc" && s.cend() - s.begin() == 4 &&
         std::to_address(s.begin()) == s.data();
}());
