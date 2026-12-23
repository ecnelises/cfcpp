/* cf-test
purpose = "Instantiate the failing destructor for an indirectly destroyed member."
clauses = ["temp.inst","class.dtor"]
mode = "diagnose"
code = "E.static_assert"
*/
template <class T> struct X {
  ~X() { static_assert(sizeof(T) == 0); } // cf-fail
};
struct S {
  X<int> x;
};
int main() { S s; }
