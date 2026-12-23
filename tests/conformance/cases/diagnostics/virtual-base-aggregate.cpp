/* cf-test
purpose = "A virtual base disqualifies an otherwise aggregate class."
clauses = ["dcl.init.aggr","class.mi"]
mode = "diagnose"
code = "E.init.aggregate"
*/
struct V {};
struct A : virtual V {
  int value;
};
int main() { A x{{}, 1}; } // cf-fail
