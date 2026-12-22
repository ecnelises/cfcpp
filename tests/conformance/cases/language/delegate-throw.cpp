/* cf-test
purpose = "A throwing delegating body destroys the complete object and then its member"
clauses = ["class.base.init","except.ctor"]
mode = "run"
result = 42
*/
int state = 0;
struct Part {
  ~Part() { state = state * 10 + 2; }
};
struct Whole {
  Part part;
  Whole(int) {}
  Whole() : Whole(0) { throw 1; }
  ~Whole() { state = 4; }
};
int main() {
  try {
    Whole w;
  } catch (int) {
    return state;
  }
  return 1;
}
