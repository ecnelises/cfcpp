/* cf-test
purpose = "Select the specialized destructor of an aliased class."
clauses = ["class.qual", "temp.expl.spec"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  ~O() { g = 1; }
};
using Y = O<int>;
template<> Y::~O() { g = 42; }
int main() {
  {
    Y v;
  }
  return g;
}
