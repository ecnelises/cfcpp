/* cf-test
purpose = "Observe the evaluator policy for a launder precondition violation during substitution."
clauses = ["ptr.launder", "expr.const"]
mode = "run"
profile = "constexpr-library-ub"
result = 42
*/
#include <new>
template<bool> struct Flag {};
template<class T> concept Accepted = requires {
  typename Flag<std::launder(static_cast<T*>(nullptr)) == nullptr>;
};
int main() { return Accepted<int> ? 0 : 42; }
