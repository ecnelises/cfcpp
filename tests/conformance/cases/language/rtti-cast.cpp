/* cf-test
purpose = "A run-time cast finds a unique public sibling and returns null for unrelated types."
clauses = ["expr.dynamic.cast"]
mode = "run"
result = 42
*/
struct Left { virtual int l() { return 1; } };
struct Right { int value = 42; virtual int r() { return 2; } };
struct Join : Left, Right {};
struct Other : Left {};
int check(Left* p) {
    auto sibling = dynamic_cast<Right*>(p);
    auto child = dynamic_cast<Join*>(p);
    return sibling && child && !dynamic_cast<Other*>(p) &&
           dynamic_cast<void*>(sibling) == child ? sibling->value : 1;
}
int main() {
    Join j;
    Left* n = nullptr;
    return dynamic_cast<Join*>(n) == nullptr ? check(&j) : 1;
}
