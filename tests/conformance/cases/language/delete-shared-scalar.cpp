/* cf-test
purpose = "Deleting an earlier arm calls the implicit final overrider and the sized deallocator for the complete type."
clauses = ["expr.delete", "class.mi", "class.dtor", "class.free"]
hosted = true
mode = "run"
result = 42
*/
#include <new>
int trace;
struct Side {
  virtual ~Side() { trace = trace * 10 + 2; }
};
struct Arm : virtual Side {
  ~Arm() override { trace = trace * 10 + 4; }
};
struct Item : virtual Arm {};
struct Later : Item {
  int n = 17;
  static void operator delete(void *p, decltype(sizeof(0)) n) {
    if (n != sizeof(Later))
      trace = 0;
    ::operator delete(p);
  }
};
int main() {
  Arm *p = new Later;
  delete p;
  return trace;
}
