/* cf-test
purpose = "Expand a qualified custom attribute token."
clauses = ["cpp.cond", "dcl.attr.grammar"]
mode = "constexpr"
*/
#define NS cfcpp
#define EXT literal_max
#if __has_cpp_attribute(NS :: EXT) != 1
#error Missing literal limit extension
#endif
#if __has_cpp_attribute(namespace::while) || __has_cpp_attribute(and::not)
#error Unknown vendor attribute
#endif
static_assert(true);
