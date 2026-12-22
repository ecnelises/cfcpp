/* cf-test
purpose = "Integer insertion in a default stream uses decimal formatting and preserves the sign."
clauses = ["ostream.inserters.arithmetic"]
mode = "run"
result = 0
stdout = "42 -7\n"
hosted = true
*/
#include <iostream>
int main() {
    std::cout << 42 << ' ' << -7 << '\n';
}
