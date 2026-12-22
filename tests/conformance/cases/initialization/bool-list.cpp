/* cf-test
purpose = "A nonconstant bool initializing another bool is not a narrowing conversion."
clauses = ["dcl.init.list"]
mode = "run"
result = 0
*/
struct Flags { bool active; };
int selected(bool active) {
    Flags flags{active};
    bool copy{flags.active};
    return copy;
}
int main() { return selected(true) == 1 && selected(false) == 0 ? 0 : 1; }
