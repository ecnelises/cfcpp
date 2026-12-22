/* cf-test
purpose = "An if consteval statement selects the first branch in manifestly constant evaluation."
clauses = ["stmt.if","expr.const"]
mode = "run"
result = 23
years = [23,26]
*/
constexpr int mode() {
    if consteval { return 20; }
    else { return 23; }
}
static_assert(mode() == 20);
int main() { return mode(); }
