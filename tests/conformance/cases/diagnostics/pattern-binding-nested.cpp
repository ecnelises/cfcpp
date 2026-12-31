/* cf-test
purpose = "Keep the point of failure inside a callee reached via an explicit object in another member."
clauses = ["temp.inst", "temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct Incomplete;
template<class T> struct Box {
  int inner() { return T{}.field; } // cf-fail
  int middle() { return this->inner(); }
  int outer() { return middle(); }
};
int main() { return Box<Incomplete>{}.outer(); }
