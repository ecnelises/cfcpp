/* cf-test
purpose = "Catching a rethrow inside the current handler must restore the previous handler stack."
clauses = ["propagation","expr.throw"]
mode = "run"
result = 42
*/
#include <exception>
int main() {
    try { throw 42; }
    catch (int) {
        try { throw; }
        catch (int) {}
        if (!std::current_exception()) return 1;
    }
    return std::current_exception() ? 2 : 42;
}
