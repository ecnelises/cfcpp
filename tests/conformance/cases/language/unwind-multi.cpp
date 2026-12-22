/* cf-test
purpose = "An implicit destructor unwinds earlier members and base subobjects after a member throws."
clauses = ["except.ctor","class.dtor"]
mode = "run"
result = 42
hosted = false
*/
int n;
struct Part {
  int id;
  ~Part() { n = n * 10 + id; }
};
struct Base {
  Part p;
};
struct Member {
  ~Member() noexcept(false) { throw 21; }
};
struct D : Base {
  Part q;
  Member r;
};
int main() {
  try {
    D d{{{1}}, {2}, {}};
  } catch (int x) {
    return x + n;
  }
  return 1;
}
