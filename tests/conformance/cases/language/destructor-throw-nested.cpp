/* cf-test
purpose = "A nested destructor propagates its member's exception through two layers of remaining subobjects."
clauses = ["except.ctor", "class.dtor"]
mode = "run"
result = 42
hosted = false
*/
int trace;
struct Mark {
  int value;
  ~Mark() { trace = 10 * trace + value; }
};
struct Throw {
  ~Throw() noexcept(false) { throw 42; }
};
struct Inner {
  Mark before{2};
  Throw last;
  ~Inner() { trace = trace * 10 + 3; }
};
struct Outer {
  Mark first{1};
  Inner second;
  ~Outer() { trace = 4; }
};
int main() {
  try {
    Outer object;
  } catch (int n) {
    return trace == 4321 ? n : 1;
  }
  return 2;
}
