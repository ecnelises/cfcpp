/* cf-test
purpose = "Assigning through a string's constant iterator is ill-formed."
clauses = ["string.iterators", "iterator.concept.contiguous"]
mode = "diagnose"
code = "E.type.modify"
*/
#include <string>
int main() {
  std::string s = "abc";
  *s.cbegin() = 'x'; // cf-fail
}
