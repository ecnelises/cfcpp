/* cf-test
purpose = "An auto reference deduces the referred-to type and retains the binding."
clauses = ["dcl.type.auto.deduct","dcl.init.ref"]
mode = "run"
result = 42
*/
int main() {
    int n = 17;
    auto& r = n;
    r += 25;
    return n;
}
