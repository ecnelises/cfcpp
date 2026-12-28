export module semantic_nominate_rev;
namespace A {
inline int pick(long) { return 1; }
} // namespace A
namespace B {
inline int pick(int) { return 42; }
} // namespace B
using namespace B;
using namespace A;
export template<class T> int run(T x) { return pick(x); }
