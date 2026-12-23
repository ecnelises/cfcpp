/* cf-test
purpose = "Instantiate the failing destructor for a delete expression even for null."
clauses = ["temp.inst","class.dtor"]
mode = "diagnose"
code = "E.static_assert"
*/
template <class T> struct X {
  ~X() { static_assert(sizeof(T) == 0); } // cf-fail
};
int main() {
  X<int> *p = nullptr;
  delete p;
}
