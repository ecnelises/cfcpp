/* cf-test
purpose = "A destructor function-try-block catches an exception from a virtual base defined in another unit."
clauses = ["class.dtor", "class.mi", "basic.link", "except.ctor"]
units = ["units/virtual_dtor_handler.cc"]
mode = "run"
result = 42
*/
struct Root {
  ~Root() noexcept(false);
};
struct Arm : virtual Root {
  ~Arm() noexcept(false);
};
Root::~Root() noexcept(false) { throw 13; }
int main() {
  try {
    Arm a;
  } catch (int n) {
    return n;
  }
  return 1;
}
