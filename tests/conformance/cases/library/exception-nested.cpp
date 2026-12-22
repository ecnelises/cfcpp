/* cf-test
purpose = "A nested_exception retains the currently handled exception across a later throw."
clauses = ["except.nested"]
mode = "run"
result = 42
*/
#include <exception>
struct Layer : std::nested_exception {};
void outer() {
    try { throw 42; }
    catch (...) { throw Layer{}; }
}
int main() {
    try { outer(); }
    catch (const Layer& e) {
        try { std::rethrow_if_nested(e); }
        catch (int value) { return value; }
    }
    return 2;
}
