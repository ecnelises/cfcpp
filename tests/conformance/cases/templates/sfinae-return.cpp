/* cf-test
purpose = "A substituted invalid return type removes only that candidate from the overload set."
clauses = ["temp.deduct","meta.trans.other"]
mode = "run"
result = 0
*/
#include <type_traits>
template<class T> std::enable_if_t<std::is_integral_v<T>, int> choose(T) { return 42; }
int choose(...) { return -1; }
int main() {
    return choose(1.25) == -1 && choose(5) == 42 && choose(3.0f) == -1 ? 0 : 1;
}
