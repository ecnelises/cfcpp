/* cf-test
purpose = "The argument of a consteval constructor must support constant evaluation."
clauses = ["dcl.constexpr","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Required { int data; consteval Required(int x) : data(x) {} };
int get(Required value) { return value.data; }
int bad(int runtime) {
    return get(runtime); // cf-fail
}
