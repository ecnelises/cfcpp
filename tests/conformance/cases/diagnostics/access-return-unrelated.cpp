/* cf-test
purpose = "An unrelated member definition cannot name the private type of another class"
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Data { using Key = int; };
struct Other { int get(); };
Data::Key Other::get() { return 42; } // cf-fail
