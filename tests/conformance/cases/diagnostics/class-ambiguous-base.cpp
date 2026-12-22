/* cf-test
purpose = "The nonvirtual diamond contains two base subobjects and cannot implicitly convert to a unique pointer."
clauses = ["class.mi","conv.ptr"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct Base {};
struct Left : Base {};
struct Right : Base {};
struct Join : Left, Right {};
Base* select(Join* p) {
    return p; // cf-fail
}
