/* cf-test
purpose = "Unparenthesized names retain their declared type while parenthesized lvalues deduce a reference."
clauses = ["dcl.spec.auto","dcl.type.auto.deduct","dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Item { int value; };
constexpr decltype(auto) item(Item& x) { return (x.value); }
constexpr decltype(auto) value(Item& x) { return x.value; }
constexpr auto& alias(int& i) { return i; }
constexpr auto* address(int& i) { return &i; }
int main() {
    Item x{36};
    static_assert(std::is_same_v<decltype(item(x)), int&>);
    static_assert(std::is_same_v<decltype(value(x)), int>);
    decltype(auto) ref = item(x);
    ref += 4;
    alias(x.value)++;
    ++*address(x.value);
    return value(x);
}
