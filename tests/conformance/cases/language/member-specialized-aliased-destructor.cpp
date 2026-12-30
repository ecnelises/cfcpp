/* cf-test
purpose = "Define the destructor through a direct alias to the nested class."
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
using Z = Y::R;
template<> Z::~R() { g = 42; }
int main() {
  {
    Z v;
  }
  return g;
}
