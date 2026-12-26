/* cf-test
purpose = "An exception from a destructor body unwinds its locals and then its members and base."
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
struct Base {
  ~Base() { trace = trace * 10 + 1; }
};
struct Owner : Base {
  Log member{2};
  ~Owner() noexcept(false) {
    Log local{3};
    throw 42;
  }
};
int main() {
  try {
    Owner o;
  } catch (int n) {
    return trace == 321 ? n : 1;
  }
  return 2;
}
