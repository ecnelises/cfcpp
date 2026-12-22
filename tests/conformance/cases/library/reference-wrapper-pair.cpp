/* cf-test
purpose = "make_pair unwraps reference wrappers while applying ordinary decay to value arguments."
clauses = ["pairs.spec","meta.trans.other","refwrap.helpers"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
    int n = 20;
    auto p = std::make_pair(std::ref(n),22);
    static_assert(std::is_same_v<decltype(p),std::pair<int&,int>>);
    p.first += p.second;
    return n;
}
