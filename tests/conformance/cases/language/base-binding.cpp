/* cf-test
purpose = "Decomposition names the non-static data members of one base subobject."
clauses = ["dcl.struct.bind"]
mode = "run"
result = 42
*/
struct Parent { int a; int b; };
struct Child : Parent {};
int main() {
    Child x{{40,2}};
    auto& [p,q] = x;
    p += q;
    return x.a;
}
