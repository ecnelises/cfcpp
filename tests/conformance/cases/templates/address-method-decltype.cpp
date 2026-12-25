/* cf-test
purpose = "An address in decltype uses explicit defaults without instantiating a discarded body."
clauses = ["over.over", "temp.arg.explicit", "dcl.type.decltype"]
mode = "run"
result = 42
*/
struct Box {
  template<class T = int> int get(T) { static_assert(sizeof(T) == 0); return 0; }
};
using Op = int (Box::*)(int);
decltype(&Box::get<>) p = nullptr;
int main() { Op q = p; return q == nullptr ? 42 : 0; }
