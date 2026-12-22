/* cf-test
purpose = "Const and void pointer casts respect the source value category and share ownership of the original object."
clauses = ["util.smartptr.shared.cast","util.smartptr.shared.obs"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
int main() {
    auto a = std::make_shared<int>(42);
    std::shared_ptr<const int> c = a;
    auto b = std::const_pointer_cast<int>(std::move(c));
    auto d = std::static_pointer_cast<void>(a);
    auto e = std::static_pointer_cast<int>(d);
    return !c && e == a && a.use_count() == 4 ? *b : 1;
}
