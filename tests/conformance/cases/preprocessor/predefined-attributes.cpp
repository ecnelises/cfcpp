/* cf-test
purpose = "Report standard attribute versions after preprocessing."
clauses = ["cpp.cond", "dcl.attr.grammar"]
mode = "constexpr"
*/
#define ATTRIBUTE nodiscard
#if !defined(__has_cpp_attribute)
#error Missing attribute query
#endif
#if __has_cpp_attribute(ATTRIBUTE) != 201907L || __has_cpp_attribute(no_unique_address) != 201803L
#error Wrong version for a declaration attribute
#endif
#if __has_cpp_attribute(noreturn) != 200809L || __has_cpp_attribute(deprecated) != 201309L
#error Wrong version for a function attribute
#endif
#if __has_cpp_attribute(maybe_unused) != 201603L || __has_cpp_attribute(fallthrough) != 201603L
#error Wrong version for a diagnostic attribute
#endif
#if __has_cpp_attribute(likely) != 201803L || __has_cpp_attribute(unlikely) != 201803L
#error Wrong branch attribute version
#endif
#if __has_cpp_attribute(vendor::other)
#error Unknown extension
#endif
static_assert(true);
