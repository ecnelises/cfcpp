/* cf-test
purpose = "A constructor cannot explicitly initialize more than one variant of a union."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.union.initializer"
*/
union Slot {
    int x;
    int y;
    Slot() : x(0), y(1) {} // cf-fail
};
