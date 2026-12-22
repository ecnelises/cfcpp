/* cf-test
purpose = "The non-type target of bind_front cannot be a null function pointer"
clauses = ["func.bind.partial"]
mode = "diagnose"
years = [26]
code = "E.static_assert"
*/
#include <functional>
using Fn = int (*)(int);
auto fn = std::bind_front<static_cast<Fn>(nullptr)>(); // cf-fail
