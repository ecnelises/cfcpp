/* cf-test
purpose = "Reject ambiguous equally constrained prospective destructors."
clauses = ["class.dtor"]
mode = "diagnose"
code = "E.dtor.ambiguous"
years = [20, 23, 26]
*/
template <class T>
struct Bad {
  T v;
  ~Bad() requires (sizeof(T) >= 4) = default;
  ~Bad() requires (alignof(T) >= 4) = default; // cf-fail
};

int main() {
  Bad<int> b{1};
  return b.v;
}
