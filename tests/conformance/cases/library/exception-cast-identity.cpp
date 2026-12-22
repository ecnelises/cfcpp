/* cf-test
purpose = "References from two owners of the same exception remain identical across owner release."
clauses = ["propagation"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <exception>
struct X {
  int n;
};
int main() {
  auto p = std::make_exception_ptr(X{42});
  auto p2 = p;
  auto first = std::exception_ptr_cast<X>(p);
  p = nullptr;
  auto second = std::exception_ptr_cast<X>(p2);
  return first && second && &*first == &*second ? first->n : 1;
}
