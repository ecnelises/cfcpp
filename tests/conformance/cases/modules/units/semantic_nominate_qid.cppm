export module semantic_nominate_qid;
namespace A {
inline int pick(int) { return 0; }
} // namespace A
namespace B {
template<class T> int pick(T) { return 42; }
} // namespace B
namespace API {
using namespace A;
using namespace B;
} // namespace API
export template<class T> int run(T x) { return API::pick<T>(x); }
