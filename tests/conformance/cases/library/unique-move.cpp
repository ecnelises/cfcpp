/* cf-test
purpose = "Factory arguments are forwarded and a single non-null pointer survives move construction, assignment and self move."
clauses = ["unique.ptr.create","unique.ptr.single.ctor","unique.ptr.single.asgn","unique.ptr.single.observers","unique.ptr.special"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <utility>
struct Input {
    int i;
    Input(int x) : i(x) {}
    Input(const Input&) = delete;
};
struct Box {
    int v;
    Box(Input&& x, int k) : v(x.i + k) {}
};
int main() {
    auto first = std::make_unique<Box>(Input{40}, 2);
    auto original = first.get();
    auto second = std::move(first);
    std::unique_ptr<Box> third;
    third = std::move(second);
    third = std::move(third);
    if (first || second != nullptr || !third || third.get() != original)
        return 1;
    if (nullptr != first || third != third || (third <=> third) != 0)
        return 2;
    return third->v;
}
