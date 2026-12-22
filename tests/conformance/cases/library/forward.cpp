/* cf-test
purpose = "Perfect forwarding preserves value category, exchange returns the old object."
clauses = ["forward","utility.exchange"]
mode = "run"
result = 42
*/
#include <utility>
int select(int&) { return 10; }
int select(int&&) { return 15; }
template<class T> int relay(T&& v) { return select(std::forward<T>(v)); }
int main() {
    int a = 2;
    int old = std::exchange(a, 15);
    return old + a + relay(a) + relay(std::move(1));
}
