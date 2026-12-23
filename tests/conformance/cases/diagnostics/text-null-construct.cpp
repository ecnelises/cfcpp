/* cf-test
purpose = "Reject construction of a string from nullptr."
clauses = ["string.cons"]
mode = "diagnose"
code = "E.overload.deleted"
years = [23,26]
*/
#include <string>
int main() { std::string s(nullptr); } // cf-fail
