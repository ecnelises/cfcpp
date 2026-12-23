/* cf-test
purpose = "Instantiate the failing destructor for allocation of an array."
clauses = ["temp.inst","class.dtor"]
mode = "diagnose"
code = "E.static_assert"
*/
template <class T> struct X {
  ~X() { static_assert(sizeof(T) == 0); } // cf-fail
};
int main() {
  auto p = new X<int>[2];
  delete[] p;
}
