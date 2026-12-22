/* cf-test
purpose = "A shared array of const elements exposes read-only initialized objects of the requested element type."
clauses = ["util.smartptr.shared.create","util.smartptr.shared.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
int main() {
    auto a = std::make_shared<const int[2]>(21);
    return a[0] + a[1];
}
