/* cf-test
purpose = "A pointer to a non-const member function cannot be called on a const object."
clauses = ["expr.mptr.oper"]
mode = "diagnose"
code = "E.member.qualifier"
*/
struct X { int f() { return 42; } };
int main() {
    const X x{};
    return (x.*&X::f)(); // cf-fail
}
