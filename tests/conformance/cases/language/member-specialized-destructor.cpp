/* cf-test
purpose = "Define an ordinary destructor using an alias as qualifier."
clauses = ["class.qual", "class.dtor"]
mode = "run"
result = 42
*/
int n;
struct A {
  ~A();
};
using B = A;
B::~A() { n = 42; }
int main() {
  {
    A t;
  }
  return n;
}
