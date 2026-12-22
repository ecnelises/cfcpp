/* cf-test
purpose = "Reserved storage contains no live elements until emplacement. Pop and clear end the right lifetimes."
clauses = ["vector.capacity","vector.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
int live;
struct Object {
  int n;
  Object(int a, int b) : n(a+b) { ++live; }
  Object(const Object&)=delete;
  Object(Object&& a) noexcept : n(a.n) { ++live; }
  ~Object() { --live; }
};
int main() {
  std::vector<Object> v;
  v.reserve(2);
  if (live) return 1;
  auto& first=v.emplace_back(20,22);
  if (first.n!=42 || live!=1) return 2;
  v.emplace_back(4,6);
  v.reserve(6);
  if (live!=2) return 3;
  v.pop_back();
  if (live!=1) return 4;
  int n=v.back().n;
  v.clear();
  return live ? 5 : n;
}
