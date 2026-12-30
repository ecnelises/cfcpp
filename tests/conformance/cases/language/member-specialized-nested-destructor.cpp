/* cf-test
purpose = "Keep a destructor bound to the nested class following the outer alias."
clauses = ["class.qual", "class.dtor"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  struct R {
    ~R() { g = 1; }
  };
};
using Y = O<int>;
template<> Y::R::~R() { g = 42; }
int main() {
  {
    Y::R v;
  }
  return g;
}
