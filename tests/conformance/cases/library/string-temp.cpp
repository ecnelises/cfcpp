/* cf-test
purpose = "Destruction of a temporary string completes within constant evaluation."
clauses = ["string.cons","string.capacity","class.temporary"]
mode = "constexpr"
*/
#include <string>
static_assert(std::string("hello").size() == 5);
static_assert(std::string("abc", 2).size() == 2);
