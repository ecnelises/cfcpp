/* cf-test
purpose = "Accept a null pointer in both ordinary deallocation functions."
clauses = ["new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
int main() {
  ::operator delete((void *)nullptr);
  ::operator delete[](nullptr);
  return 42;
}
