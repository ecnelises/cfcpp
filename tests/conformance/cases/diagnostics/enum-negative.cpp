/* cf-test
purpose = "An explicit negative enumerator cannot be converted to the fixed unsigned type."
clauses = ["dcl.enum"]
mode = "diagnose"
code = "E.enum.range"
*/
enum class Index : unsigned long long {
    negative = -1 // cf-fail
};
