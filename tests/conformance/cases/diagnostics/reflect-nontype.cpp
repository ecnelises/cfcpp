/* cf-test
purpose = "A variable cannot be spliced as a type"
clauses = ["basic.splice"]
mode = "diagnose"
code = "E.splice.type"
years = [26]
*/
int x;
using X = [:^^x:]; // cf-fail
