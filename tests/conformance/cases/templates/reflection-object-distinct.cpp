/* cf-test
purpose = "Do not merge overloads whose structural arguments reflect different types at equal handle positions."
clauses = ["temp.type", "temp.arg.nontype", "basic.link"]
years = [26]
units = ["units/reflection-object-distinct.cc"]
reference_requires = {__cpp_lib_reflection = 202603}
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct Tag { info key; };
template<Tag> struct Box { int value; };
int use(Box<Tag{^^float}>) { return 42; }
int main() { return use(Box<Tag{^^float}>{42}); }
