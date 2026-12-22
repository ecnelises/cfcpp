/* cf-test
purpose = "A conversion function on a temporary wrapper returning an lvalue reference preserves the referent beyond the full expression."
clauses = ["class.conv.fct","dcl.init.ref","basic.life"]
mode = "run"
result = 42
*/
struct Alias {
    int& n;
    operator int&() const noexcept { return n; }
};
int main() {
    int n = 40;
    int& r = Alias{n};
    r += 2;
    return n;
}
