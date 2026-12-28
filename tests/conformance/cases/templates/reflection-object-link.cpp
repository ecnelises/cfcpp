/* cf-test
purpose = "Link a structural argument containing a reflection across independent translation units despite different reflection creation order."
clauses = ["temp.type", "temp.arg.nontype", "basic.link"]
years = [26]
units = ["units/reflection-object-link.cc"]
reference_requires = {__cpp_lib_reflection = 202603}
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct Tag { info key; };
template<Tag> struct Box { int value; };
constexpr auto extra = ^^short;
int use(Box<Tag{^^long}>);
int main() { return use(Box<Tag{^^long}>{42}); }
