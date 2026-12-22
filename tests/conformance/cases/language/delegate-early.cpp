/* cf-test
purpose = "A throwing target constructor unwinds members and skips the complete destructor"
clauses = ["class.base.init","except.ctor"]
mode = "run"
result = 42
*/
int state = 0;
struct Part {
  ~Part() { state = 42; }
};
struct Whole {
  Part part;
  Whole(int) { throw 1; }
  Whole() : Whole(0) { state = 1; }
  ~Whole() { state = 2; }
};
int main() {
  try {
    Whole w;
  } catch (int) {
    return state;
  }
  return 1;
}
