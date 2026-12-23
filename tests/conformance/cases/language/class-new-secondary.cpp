/* cf-test
purpose = "Adjust a secondary base before virtual deallocation."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
struct X {
  int x;
  virtual ~X() { ++count; }
};
struct Y {
  int y;
  virtual ~Y() { ++count; }
};
struct Z : X, Y {
  void operator delete(void *p) {
    count += 40;
    ::operator delete(p);
  }
};
int main() {
  Y *p = new Z;
  delete p;
  return count;
}
