/* cf-test
purpose = "The what string remains accessible after copying the exception and modifying the original message."
clauses = ["runtime.error","exception"]
mode = "run"
result = 42
hosted = true
*/
#include <stdexcept>
#include <string>
int main() {
    std::string s = "before";
    std::runtime_error a(s);
    std::runtime_error b(a);
    s[0] = 'X';
    try { throw b; }
    catch (const std::exception& e) {
        return std::string(e.what()) == "before" ? 42 : 1;
    }
}
