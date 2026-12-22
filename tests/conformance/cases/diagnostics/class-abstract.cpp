/* cf-test
purpose = "An abstract class cannot be instantiated as a complete object."
clauses = ["class.abstract"]
mode = "diagnose"
code = "E.class.abstract"
*/
struct A { virtual int f() = 0; };
A bad; // cf-fail
