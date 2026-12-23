/* cf-test
purpose = "Insert at the front even when the container deletes its address operator"
clauses = ["front.inserter","front.insert.iter.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct Sequence {
  using value_type = int;
  int a[2]{};
  int n = 0;
  void push_front(int x) {
    if (n)
      a[1] = a[0];
    a[0] = x;
    ++n;
  }
  Sequence *operator&() = delete;
};
int main() {
  Sequence s;
  auto i = std::front_inserter(s);
  const int a = 2;
  *i++ = a;
  *++i = 4;
  return s.a[0] * 10 + s.a[1];
}
