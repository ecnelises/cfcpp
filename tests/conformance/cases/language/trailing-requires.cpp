/* cf-test
purpose = "The more constrained of otherwise equivalent viable templates is preferred."
clauses = ["temp.constr","over.match.best"]
mode = "run"
result = 42
*/
#include <concepts>
template<class T> int rank(T) { return 1; }
template<class T> int rank(T) requires std::integral<T> { return 42; }
int main() { return rank(1.0) == 1 ? rank(3) : 0; }
