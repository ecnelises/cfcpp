/* cf-test
purpose = "Instantiate the failing destructor for a by-value parameter."
clauses = ["temp.inst","class.dtor"]
mode = "diagnose"
code = "E.static_assert"
*/
template <class T> struct X {
  ~X() { static_assert(sizeof(T) == 0); } // cf-fail
};
void use(X<int>);
int main() { use({}); }
