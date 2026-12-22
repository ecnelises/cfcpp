/* cf-test
purpose = "A structured binding with a reference specifier aliases the two data members."
clauses = ["dcl.struct.bind"]
mode = "run"
result = 42
*/
struct Pair { int a; int b; };
int main() {
    Pair p{6, 7};
    auto& [x, y] = p;
    x *= y;
    return p.a;
}
