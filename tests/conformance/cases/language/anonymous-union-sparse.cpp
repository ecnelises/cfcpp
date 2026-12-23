/* cf-test
purpose = "Preserve the active elements of a partial anonymous union array."
clauses = ["class.union.anon","basic.memobj","obj.lifetime"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_start_lifetime = 202603}
*/
#include <memory>
#include <new>
struct A {
  struct X {
    int i, j;
  };
  struct Y {
    X x1, x2;
  };
  union {
    int i;
    int arr[4];
    Y y;
  };
};
constexpr A x = [] {
  A a;
  std::start_lifetime(a.arr);
  new (&a.arr[1]) int(40);
  a.arr[2] = 2;
  return a;
}();
int main() { return x.arr[1] + x.arr[2]; }
