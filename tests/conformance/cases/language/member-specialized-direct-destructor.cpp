/* cf-test
purpose = "Complete a delayed nested class for a destructor specialization."
clauses = ["class.qual", "temp.mem.class"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  struct R {
    ~R() { g = 1; }
  };
};
template<> O<int>::R::~R() { g = 42; }
int main() {
  {
    O<int>::R v;
  }
  return g;
}
