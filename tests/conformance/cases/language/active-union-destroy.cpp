/* cf-test
purpose = "Construct another member explicitly after ending an object lifetime"
clauses = ["class.union","basic.life"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
union U {
  int a;
  int b;
};
int main() {
  U u{1};
  std::destroy_at(&u.a);
  std::construct_at(&u.b, 42);
  return u.b;
}
