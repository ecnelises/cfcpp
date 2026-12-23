/* cf-test
purpose = "A nonzero base offset applies to an unqualified inherited field assignment."
clauses = ["class.member.lookup", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Pad {
  int tag = 5;
};
struct Base {
  int count = 1;
};
struct Mid : Base {};
struct Derived : Pad, Mid {
  constexpr int edit() {
    count += 36;
    return count + tag;
  }
};
using count = long;
constexpr int run() {
  Derived d;
  return d.edit();
}
static_assert(run() == 42);
int main() { return run(); }
