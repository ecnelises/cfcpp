/* cf-test
purpose = "A reference cannot be a non-static data member of a union."
clauses = ["class.union"]
mode = "diagnose"
code = "E.union.reference"
*/
union Slot {
    int& ref; // cf-fail
};
