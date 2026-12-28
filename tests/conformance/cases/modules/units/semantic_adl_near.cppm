export module semantic_adl_near;
inline int pick(int) { return 1; }
namespace API {
inline int pick(long) { return 42; }
export template<class T> int run(T x) { return pick(x); }
} // namespace API
