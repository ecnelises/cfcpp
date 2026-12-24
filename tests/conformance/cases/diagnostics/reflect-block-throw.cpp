/* cf-test
purpose = "A consteval block must be a constant expression"
clauses = ["dcl.pre"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
consteval { throw 42; } // cf-fail
