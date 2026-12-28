export module semantic_adl_hiding;
inline int pick(long) { return 1; }
namespace API {
template<class U> int pick(U) { return 42; }
export template<class T> int run(T x) { return pick(x); }
} // namespace API
