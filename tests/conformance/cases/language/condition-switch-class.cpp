/* cf-test
purpose = "A switch condition can undergo a unique implicit conversion to an integral type."
clauses = ["stmt.switch","stmt.pre","class.conv.fct"]
mode = "run"
result = 42
*/
struct Code {
    int v;
    operator int() const { return v; }
};
int main() {
    switch (Code c{42}) {
        case 42: return c.v;
        default: return 0;
    }
}
