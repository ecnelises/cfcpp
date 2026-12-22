/* cf-test
purpose = "INVOKE with a specified reference result cannot create a temporary object that would immediately dangle."
clauses = ["func.require","func.invoke"]
mode = "diagnose"
years = [23,26]
code = "E.overload.none"
*/
#include <functional>
int f() { return 42; }
int main() {
    return std::invoke_r<const int&>(f); // cf-fail
}
