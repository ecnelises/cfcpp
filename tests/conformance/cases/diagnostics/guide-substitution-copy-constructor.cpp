/* cf-test
purpose = "A fictional function inherited from an explicit constructor cannot deduce a copy initializer."
clauses = ["over.match.class.deduct","temp.deduct","temp.inst"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <class T> struct Pair {
  explicit Pair(T) {}
};
int main() { Pair p = 42; } // cf-fail
