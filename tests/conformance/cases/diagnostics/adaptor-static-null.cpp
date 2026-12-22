/* cf-test
purpose = "The C++26 non-type target of not_fn cannot be a null function pointer"
clauses = ["func.not.fn"]
mode = "diagnose"
years = [26]
code = "E.static_assert"
*/
#include <functional>
using Fn = bool (*)(int);
auto fn = std::not_fn<static_cast<Fn>(nullptr)>(); // cf-fail
