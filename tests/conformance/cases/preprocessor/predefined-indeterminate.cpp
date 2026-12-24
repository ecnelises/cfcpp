/* cf-test
purpose = "Expose indeterminate after removal of carries_dependency."
clauses = ["cpp.cond", "dcl.attr.indet"]
mode = "constexpr"
years = [26]
*/
#if __has_cpp_attribute(carries_dependency)
#error Removed attribute
#endif
#if __has_cpp_attribute(indeterminate) != 202403L
#error Missing attribute
#endif
static_assert(true);
