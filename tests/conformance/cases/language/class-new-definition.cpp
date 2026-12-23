/* cf-test
purpose = "Match out-of-class definitions of static allocation operators."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
struct S {
  void *operator new(std::size_t);
  void operator delete(void *);
};
void *S::operator new(std::size_t n) {
  count = 40;
  return ::operator new(n);
}
void S::operator delete(void *p) {
  count += 2;
  ::operator delete(p);
}
int main() {
  delete new S;
  return count;
}
