export module semantic_nominate_adlbetter;
namespace A {
inline int pick(long) { return 1; }
} // namespace A
namespace B {
inline int pick(int) { return 2; }
} // namespace B
using namespace A;
using namespace B;
export template<class T> int run(T x) { return pick(x); }
