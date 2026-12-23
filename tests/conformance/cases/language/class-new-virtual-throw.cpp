/* cf-test
purpose = "Release storage after a throwing virtual destructor."
clauses = ["expr.new","expr.delete","except.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
struct X {
  virtual ~X() noexcept(false) { throw 41; }
  void operator delete(void *p) {
    ++count;
    ::operator delete(p);
  }
};
struct Y : X {};
int main() {
  try {
    X *p = new Y;
    delete p;
  } catch (int v) {
    return v + count;
  }
  return 1;
}
