/* cf-test
purpose = "Instantiate the failing destructor for an automatic variable."
clauses = ["temp.inst","class.dtor"]
mode = "diagnose"
code = "E.static_assert"
*/
template <class T> struct X {
  ~X() { static_assert(sizeof(T) == 0); } // cf-fail
};
int main() { X<int> x; }
