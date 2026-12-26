/* cf-test
purpose = "When a member destructor throws, destroy only the remaining members and bases before entering the handler."
clauses = ["except.ctor", "class.dtor"]
mode = "run"
result = 42
hosted = false
*/
int trace;
struct Log {
  int n;
  ~Log() { trace = trace * 10 + n; }
};
struct Fails {
  ~Fails() noexcept(false) {
    trace = trace * 10 + 3;
    throw 42;
  }
};
struct Base {
  ~Base() { trace = trace * 10 + 1; }
};
struct Owner : Base {
  Log first{2};
  Fails middle;
  Log last{4};
  ~Owner() { trace = 5; }
};
int main() {
  try {
    Owner o;
  } catch (int n) {
    return trace == 54321 ? n : 1;
  }
  return 2;
}
