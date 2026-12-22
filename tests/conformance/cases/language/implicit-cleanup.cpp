/* cf-test
purpose = "A failed implicit copy destroys only the fully constructed subobjects of the destination."
clauses = ["class.copy.ctor","except.ctor"]
mode = "run"
result = 42
*/
int live;
struct Member {
  int n;
  Member(int x) : n(x) { ++live; }
  Member(const Member& other) : n(other.n) {
    if(n==2) throw 12;
    ++live;
  }
  ~Member(){ --live; }
};
struct Pair { Member a, b; };
int main() {
  Pair original{1, 2};
  try {
    auto copy=original;
    return 1;
  } catch (int v) {
    return v == 12 && live == 2 ? 42 : 2;
  }
}
