/* cf-test
purpose = "Report C language linkage and the absence of a parent for an external C object and function."
clauses = ["dcl.link", "meta.reflection.queries", "meta.reflection.scope"]
mode = "constexpr"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
namespace A {
extern "C" int count;
extern "C" int value();
}
namespace B {
extern "C" {
int count = 42;
int value() { return count; }
}
}
using namespace std::meta;
static_assert(has_c_language_linkage(^^A::count));
static_assert(has_c_language_linkage(^^B::value));
static_assert(has_external_linkage(^^B::count));
static_assert(!has_parent(^^A::count) && !has_parent(^^A::value));
static_assert(^^A::count == ^^B::count && ^^A::value == ^^B::value);
