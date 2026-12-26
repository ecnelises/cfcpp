/* cf-test
purpose = "Distinguish C object names from the names of internal and member entities."
clauses = ["dcl.link", "meta.reflection.queries", "meta.reflection.scope"]
mode = "constexpr"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
namespace A {
extern "C" {
static int local;
static int read() { return local; }
struct S {
  static int n;
  int get() { return n; }
};
extern "C++" int cpp;
}
}
using namespace std::meta;
static_assert(has_internal_linkage(^^A::local));
static_assert(!has_c_language_linkage(^^A::local));
static_assert(!has_c_language_linkage(^^A::read));
static_assert(!has_c_language_linkage(^^A::S::n));
static_assert(!has_c_language_linkage(^^A::S::get));
static_assert(!has_c_language_linkage(^^A::cpp));
static_assert(parent_of(^^A::local) == ^^A);
static_assert(parent_of(^^A::S::n) == ^^A::S);
