/* cf-test
purpose = "C++23 allows equality comparison of type_info values during constant evaluation."
clauses = ["expr.typeid","type.info"]
mode = "constexpr"
years = [23,26]
*/
#include <typeinfo>
static_assert(typeid(int) == typeid(const int&));
static_assert(!(typeid(int) == typeid(long)));
