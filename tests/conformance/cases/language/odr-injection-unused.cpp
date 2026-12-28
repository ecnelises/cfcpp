/* cf-test
purpose = "Naming a specialization through a pointer does not create a competing definition of the primary."
clauses = ["basic.def.odr", "expr.const.reflect", "meta.reflection.define.aggregate", "temp.inst"]
years = [26]
units = ["units/odr-injection-unused.cc"]
reference_requires = {__cpp_lib_reflection = 202603}
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
template<class T> struct Box { T value; };
consteval {
  define_aggregate(^^Box<int>,
                   {data_member_spec(^^int, {.name = "value"})});
}
Box<int> *forward(Box<int> *);
int main() {
  Box<int> box{42};
  return forward(&box)->value;
}
