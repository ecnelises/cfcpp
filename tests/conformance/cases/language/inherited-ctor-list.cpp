/* cf-test
purpose = "Prefer an inherited initializer-list constructor in phase one."
clauses = ["class.inhctor.init", "over.match.list"]
mode = "run"
result = 42
hosted = true
*/
#include <initializer_list>
struct A {
  int n;
  A(int, int) : n(0) {}
  A(std::initializer_list<int> list) : n(0) {
    for (auto i : list)
      n += i;
  }
};
struct B : A {
  using A::A;
};
int main() {
  B b{40, 2};
  return b.n;
}
