/* cf-test
purpose = "A constant initializer cannot retain a pointer to a local object whose lifetime has ended."
clauses = ["expr.const","basic.life"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Result { int* p; };
constexpr Result make() {
    int n = 2;
    return {&n};
}
constexpr Result bad = make(); // cf-fail
