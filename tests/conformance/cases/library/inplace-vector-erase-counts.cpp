/* cf-test
purpose = "Destroy exactly the removed elements and assign once per remaining suffix element."
clauses = ["inplace.vector.modifiers"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int moved, dtors;
struct X {
  int i;
  X(int i) : i(i) {}
  X(X &&o) : i(o.i) {}
  X &operator=(X &&o) {
    i = o.i;
    ++moved;
    return *this;
  }
  ~X() { ++dtors; }
};
int main() {
  std::inplace_vector<X, 6> v;
  for (int i = 0; i < 6; ++i)
    v.emplace_back(i);
  auto r = v.erase(v.begin() + 1, v.begin() + 4);
  return r->i == 4 && v.size() == 3 && moved == 2 && dtors == 3 ? 42 : 0;
}
